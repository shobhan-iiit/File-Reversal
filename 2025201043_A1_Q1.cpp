#include <iostream>
#include <cstring>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/types.h>
#include <cerrno>
#include <cstdlib>

using namespace std;

const long long buff_size = 8192;

void rev_fun(char* buffer, long long size) {
    char *a = buffer;
    char *b = buffer + size - 1;

    while (a < b) {
        char c = *a;
        *a = *b;
        *b = c;
        a++;
        b--;
    }
}

void prog_print(long long curr, long long tot){
    if (tot == 0) return;
    int per = (int)((curr * 100) / tot);
    cout << "\rProgress: " << per << "%" << flush;
}


bool block_reversal(const char* in_file, char* outputFile, long long giv_bl_size) {

    int fd_i = open(in_file, O_RDONLY);
    int fd_o = open(outputFile, O_WRONLY | O_CREAT | O_TRUNC, 0600);

    if(fd_i == -1){
        perror("Input file is unable to open");
        return false;
    }
    if (fd_o == -1) {
        perror("Output file unable to create");
        close(fd_i);
        return false;
    }
    struct stat data_file;
    if (fstat(fd_i, &data_file) == -1) {
        perror("Error getting data about input file");
        return false;
    }

    char* stor_buff = new char[giv_bl_size];
    long long file_size = data_file.st_size;
    long long cov_byte_r;
    long long processing_data = 0;

    while ((cov_byte_r = read(fd_i, stor_buff, giv_bl_size)) > 0){
        rev_fun(stor_buff, cov_byte_r);
        
        if (write(fd_o, stor_buff, cov_byte_r) != cov_byte_r) {
            perror("Error while trying to write in output file");
            delete[] stor_buff;
            return false;
        }

        processing_data += cov_byte_r;
        prog_print(processing_data, file_size);
    }

    delete[] stor_buff;
    return true;
}


bool full_reversal(const char* in_file, char* outputFile){

    int fd_i = open(in_file, O_RDONLY);
    if(fd_i == -1){
        perror("Input file is unable to open");
        return false;
    }
    struct stat data_file;
    if (fstat(fd_i, &data_file) == -1) {
        perror("Error getting data about input file");
        return false;
    }

    long long fileSize = data_file.st_size;
    if (fileSize == 0) {
        int fd_o = open(outputFile, O_WRONLY | O_CREAT | O_TRUNC, 0600);
        if (fd_o != -1) close(fd_o);
        return true;
    }

    int fd_o = open(outputFile, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd_o == -1) {
        perror("Output file unable to create");
        return false;
    }

    char* stor_buff = new char[buff_size];
    long long processing_data = 0;
    bool first_chunk = true;
    long long remaining = fileSize;
    
    while (remaining > 0) {

        long long chunk_size = (remaining > buff_size) ? buff_size : remaining;
        long long read_pos = remaining - chunk_size;
 
        if(lseek(fd_i, read_pos, SEEK_SET) == -1) {
            perror("Seek on the given input file failed");
            delete[] stor_buff;
            return false;
        }
        long long bytes_read = read(fd_i, stor_buff, chunk_size);
        if(bytes_read <= 0) {
            perror("Reading error");
            delete[] stor_buff;
            return false;
        }

        rev_fun(stor_buff, bytes_read);
        char* write_start = stor_buff;
        long long write_length = bytes_read; 

        if (first_chunk) {
            while (write_length > 0 && (*write_start == ' ' || *write_start == '\t' || *write_start == '\n' || *write_start == '\r')) {
                write_start++;
                write_length--;
            }
            first_chunk = false;
        }
        if (write_length > 0) {
            if (write(fd_o, write_start, write_length) != write_length) {
                perror("Writing error");
                delete[] stor_buff;
                return false;
            }
        }
        remaining -= bytes_read;
        processing_data += bytes_read;
        prog_print(processing_data, fileSize);
    }

    delete[] stor_buff;
    return true;
}


bool partial_reversal(const char* in_file, char* outputFile, long long st_idx, long long ed_idx) {
    int fd_i = open(in_file, O_RDONLY);
    if(fd_i == -1){
        perror("Input file is unable to open");
        return false;
    }
    int fd_o = open(outputFile, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    if (fd_o == -1) {
        perror("Output file unable to create");
        return false;
    }
    struct stat data_file;
    if (fstat(fd_i, &data_file) == -1) {
        perror("Error getting data about input file");
        return false;
    }

    long long fileSize = data_file.st_size;
    long long processed = 0;

    if (st_idx < 0 || ed_idx >= fileSize || st_idx > ed_idx) {
        cerr << "Invalid start or end indices" << endl;
        return false;
    }

    char* stor_buff = new char[buff_size];
    long long part1size = st_idx;
    if (part1size > 0) {

        long long remaining = part1size;
        long long output_pos = 0;
        
        while (remaining > 0) {
            long long chunk_size = (remaining > buff_size) ? buff_size : remaining;
            long long read_pos = remaining - chunk_size;
            
            if (lseek(fd_i, read_pos, SEEK_SET) == -1) {
                perror("Error seeking input file");
                delete[] stor_buff;
                return false;
            }
            
            long long bytes_read = read(fd_i, stor_buff, chunk_size);
            if (bytes_read <= 0) break;

            rev_fun(stor_buff, bytes_read);
            
            if (lseek(fd_o, output_pos, SEEK_SET) == -1) {
                perror("Error seeking output file");
                delete[] stor_buff;
                close(fd_i);
                close(fd_o);
                return false;
            }
            if (write(fd_o, stor_buff, bytes_read) != bytes_read) {
                perror("Error writing to output file");
                delete[] stor_buff;
                close(fd_i);
                close(fd_o);
                return false;
            }
            
            remaining -= bytes_read;
            output_pos += bytes_read;
            processed += bytes_read;
            prog_print(processed, fileSize);
        }
    }


    if (lseek(fd_i, st_idx, SEEK_SET) == -1 || lseek(fd_o, st_idx, SEEK_SET) == -1) {
        perror("Error seeking files for part 2");
        delete[] stor_buff;
        return false;
    }

    long long part2size = ed_idx - st_idx + 1;
    long long copied = 0;

    while (copied < part2size) {
        long long remaining = part2size - copied;
        long long to_read = (remaining > buff_size) ? buff_size : remaining;
       
        long long byte_rd = read(fd_i, stor_buff, to_read);
        if (byte_rd <= 0) break;

        if (write(fd_o, stor_buff, byte_rd) != byte_rd) {
            perror("Error writing to output file");
            delete[] stor_buff;
            return false;
        }

        copied += byte_rd;
        processed += byte_rd;
        prog_print(processed, fileSize);
    }

    long long part3start = ed_idx + 1;
    long long part3size = fileSize - part3start;
    if (part3size > 0) {
        long long remaining = part3size;
        long long output_pos = part3start;
        
        while (remaining > 0) {
            long long chunk_size = (remaining > buff_size) ? buff_size : remaining;
            long long read_pos = fileSize - chunk_size;
            
            if (lseek(fd_i, read_pos, SEEK_SET) == -1) {
                perror("Error seeking input file");
                delete[] stor_buff;
                return false;
            }
            
            long long bytes_read = read(fd_i, stor_buff, chunk_size);
            if (bytes_read <= 0) break;
            
            rev_fun(stor_buff, bytes_read);
            
            if (lseek(fd_o, output_pos, SEEK_SET) == -1) {
                perror("Error seeking output file");
                delete[] stor_buff;
                return false;
            }
            
            if (write(fd_o, stor_buff, bytes_read) != bytes_read) {
                perror("Error writing to output file");
                delete[] stor_buff;
                return false;
            }
            
            remaining -= bytes_read;
            output_pos += bytes_read;
            processed += bytes_read;
            prog_print(processed, fileSize);
        }
    }

    delete[] stor_buff;
    return true;
}

int main(int argc, char* argv[]) {
    if(argc > 5) {
        cout << "Input provided is not in valid order" << endl;
        return 1;
    }
    else if(argc < 3) {
        cout << "Input provided is not in valid order" << endl;
        return 1;
    }

    const char* dir_nm = "Assignment1";
    mode_t md = 0700; 

    if (mkdir(dir_nm, md) == -1) {
        if(errno != EEXIST){
            perror("Error creating directory");
            return 1;
        }
    }
    if(chmod(dir_nm, md) == -1){
        perror("Error setting directory permissions");
        return 1;
    }

    const char* in_file = argv[1];
    char outputFile[256];
    int fg = atoi(argv[2]);
    snprintf(outputFile, sizeof(outputFile), "Assignment1/%d_%s", fg, in_file);

    bool result = false;

    if(fg == 0) {
        if(argc != 4) {
            cout << "Incorrect instruction written for 0th flag" << endl;
            return 1;
        }
        long long giv_bl_size = atoll(argv[3]);
        if (giv_bl_size <= 0) {
            cout << "Given block size must be greater than 0" << endl;
            return 1;
        }
        result = block_reversal(in_file, outputFile, giv_bl_size);
    }
    else if(fg == 1) {
        if(argc != 3) {
            cout << "Incorrect instruction written for 1st flag" << endl;
            return 1;
        }
        result = full_reversal(in_file, outputFile);
    }
    else if(fg == 2) {
        if(argc != 5){
            cout << "Incorrect instruction written for 2nd flag" << endl;
            return 1;
        }
        long long st_idx = atoll(argv[3]);
        long long ed_idx = atoll(argv[4]);
        result = partial_reversal(in_file, outputFile, st_idx, ed_idx);
    }
    else {
        cout << "Flag range must be between 0-2" << endl;
        return 1;
    }

    if(result){
        cout << "\nOutput file: " << outputFile << endl;
        return 0;
    } else {
        cerr << "File reversal failed!" << endl;
        return 1;
    }
}