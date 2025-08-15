#include <iostream>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <cstring>
#include <cstdlib>

using namespace std;

const int buff_size = 8192;

bool dir_exist(const char* dirname) {
    struct stat st;
    return (stat(dirname, &st) == 0 && S_ISDIR(st.st_mode));
}

void reverse_cont(char* buffer,int size) {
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


void print_st(const char* entity, const char* permit, bool has_perm){
    cout<<entity<<" has "<<permit<<" permissions on newfile: "<<(has_perm ? "Yes" : "No")<< endl;
}

void check_perm_file(const char* filepath, const char* fileType){
    struct stat fileStat;
    
    if (stat(filepath, &fileStat) != 0) {
        cout<<"Error getting "<<fileType<<" file permissions"<<endl;
        return;
    }
    
    mode_t mode = fileStat.st_mode;

    print_st("User", "read", mode & S_IRUSR);
    print_st("User", "write", mode & S_IWUSR);
    print_st("User", "execute", mode & S_IXUSR);
    print_st("Group", "read", mode & S_IRGRP);
    print_st("Group", "write", mode & S_IWGRP);
    print_st("Group", "execute", mode & S_IXGRP);
    print_st("Others", "read", mode & S_IROTH);
    print_st("Others", "write", mode & S_IWOTH);
    print_st("Others", "execute", mode & S_IXOTH);
}

bool verify_block_reversal(const char* oldFile, const char* newFile, int blockSize){

    int fd_curr = open(oldFile, O_RDONLY);
    int fd_nw = open(newFile, O_RDONLY);
    if (fd_curr == -1 || fd_nw == -1) {
        return false;
    }
    
    char* curr_buff = new char[blockSize];
    char* new_buff = new char[blockSize];
    int old_byte_rd, nw_byte_rd;

    while ((old_byte_rd = read(fd_curr, curr_buff, blockSize)) > 0) {
        nw_byte_rd = read(fd_nw, new_buff, blockSize);
        
        if (old_byte_rd != nw_byte_rd) {
            return false;}
        
        reverse_cont(curr_buff, old_byte_rd);
        
        if (memcmp(curr_buff, new_buff, old_byte_rd) != 0) {
            return false;
        }
    }
    delete[] curr_buff;
    delete[] new_buff;
    return true;
}

bool verify_full_reversal(const char* currfile, const char* newfile) {

    struct stat stat_curr, stat_new;
    
    if(stat(currfile, &stat_curr) != 0 || stat(newfile, &stat_new) != 0){
        return false;
    }
    if(stat_curr.st_size != stat_new.st_size){
        return false;
    }
    
    int fd_curr = open(currfile, O_RDONLY);
    int fd_nw = open(newfile, O_RDONLY);
    
    if(fd_curr == -1 || fd_nw == -1){
        return false;
    }
    
    long long fileSize = stat_curr.st_size;
    char* curr_buff = new char[buff_size];
    char* new_buff = new char[buff_size];
    
    long long curr_posn = 0;
    
    while(curr_posn < fileSize){
        int to_rd = (fileSize - curr_posn > buff_size) ? buff_size : (fileSize - curr_posn);
        
        if(lseek(fd_curr, curr_posn, SEEK_SET) == -1){
            return false;
        }
        int curr_byte_rd = read(fd_curr, curr_buff, to_rd);

        long long newPos = fileSize - curr_posn - to_rd;
        if(lseek(fd_nw, newPos, SEEK_SET) == -1){
            return false;
        }
        int new_byte_rd = read(fd_nw, new_buff, to_rd);
        
        if(curr_byte_rd != new_byte_rd || curr_byte_rd != to_rd) {
            return false;
        }
        
        reverse_cont(curr_buff, curr_byte_rd);
        
        if(memcmp(curr_buff, new_buff, curr_byte_rd) != 0){
            return false;
        }
        curr_posn += to_rd;
    }
    delete[] curr_buff;
    delete[] new_buff;
    return true;
}

bool verify_part_reversal(const char* currfile, const char* newfile, long long st_idx, long long ed_idx) {
    int fd_o = open(currfile, O_RDONLY);
    int fd_nw = open(newfile, O_RDONLY);
    
    if (fd_o == -1 || fd_nw == -1) {
        return false;
    }
    struct stat data_file;

    if (fstat(fd_o, &data_file) != 0) {
        return false;
    }
    
    long long fileSize = data_file.st_size;
    char* curr_buff = new char[buff_size];
    char* new_buff = new char[buff_size];
    bool flag_chk = true;
    
    if (st_idx > 0) {
        long long curr_posn = 0;

        while(curr_posn < st_idx && flag_chk){
            int to_rd =(st_idx - curr_posn > buff_size) ? buff_size : (st_idx - curr_posn);

            if(lseek(fd_o, curr_posn, SEEK_SET) == -1) {
                return false;
            }
            int curr_byte_rd = read(fd_o, curr_buff, to_rd);

            long long new_posn = st_idx - curr_posn - to_rd;
            if(lseek(fd_nw, new_posn, SEEK_SET) == -1){
                return false;
            }
            int new_byte_rd = read(fd_nw, new_buff, to_rd);
            
            if(curr_byte_rd != new_byte_rd){
                return false;
            }
            
            reverse_cont(curr_buff, curr_byte_rd);
            
            if(memcmp(curr_buff, new_buff, curr_byte_rd) != 0) {
                return false;
            }
            curr_posn += to_rd;
        }
    }
    
    if (st_idx <= ed_idx){
        long long part2Size = ed_idx - st_idx + 1;
        long long currentPos = 0;
        
        while(currentPos < part2Size){
            int to_rd = (part2Size - currentPos > buff_size) ? buff_size : (part2Size - currentPos);

            if(lseek(fd_o, st_idx + currentPos, SEEK_SET) == -1){
                return false;
            }
            int curr_byte_rd = read(fd_o, curr_buff, to_rd);
            
            if(lseek(fd_nw, st_idx + currentPos, SEEK_SET) == -1){
                return false;
            }
            int new_byte_rd = read(fd_nw, new_buff, to_rd);
            
            if(curr_byte_rd != new_byte_rd){
                return false;
            }
            
            if(memcmp(curr_buff, new_buff, curr_byte_rd) != 0){
                return false;
            }
            currentPos += to_rd;
        }
    }

    if (ed_idx + 1 < fileSize){
        long long part3Start = ed_idx + 1;
        long long part3Size = fileSize - part3Start;
        long long currentPos = 0;
        
        while(currentPos < part3Size){
            int to_rd = (part3Size - currentPos > buff_size) ? buff_size : (part3Size - currentPos);
            if (lseek(fd_o, part3Start + currentPos, SEEK_SET) == -1) {
                return false;
            }
            int curr_byte_rd = read(fd_o, curr_buff, to_rd);
 
            long long newPos = fileSize - currentPos - to_rd;
            if (lseek(fd_nw, newPos, SEEK_SET) == -1) {
                return false;
            }
            int new_byte_rd = read(fd_nw, new_buff, to_rd);
            
            if (curr_byte_rd != new_byte_rd) {
                return false;
            }
            
            reverse_cont(curr_buff, curr_byte_rd);
            
            if (memcmp(curr_buff, new_buff, curr_byte_rd) != 0) {
                return false;
            }
            currentPos += to_rd;
        }
    }
    delete[] curr_buff;
    delete[] new_buff;
    return flag_chk;
}

int main(int argc, char* argv[]) {

    if(argc >=8) {
        cout<<"Improper instruction"<< endl;
        return 1;
    }
    if(argc <= 4) {
        cout<<"Give proper instruction"<< endl;
        return 1;
    }
    
    const char* file_sec = argv[1];
    const char* file_ori = argv[2];
    const char* dir_name = argv[3];
    int fg = atoi(argv[4]);
    
    
    bool dir_exists = dir_exist(dir_name);
    cout << "Directory is created: " << (dir_exists ? "Yes" : "No") << endl;
    
    
    bool content_right = false;
    

    if(fg==0)
    {
       if (argc != 6) {
            cout<< "Invalid arguments for flag 0" << endl;
            return 1;
        }else{
            int blockSize = atoi(argv[5]);
            content_right = verify_block_reversal(file_ori, file_sec, blockSize);
        }    
    }
    else if(fg==1)
    {
        if (argc != 5){
            cout<<"Invalid arguments for flag 1" << endl;
            return 1;
        }else{
            content_right = verify_full_reversal(file_ori, file_sec);
        }    
    }
    else if(fg==2)
    {
        if(argc != 7){
            cout<< "Invalid arguments for flag 2" << endl;
            return 1;
        }else{
            long long startIdx = atoll(argv[5]);
            long long endIdx = atoll(argv[6]);
            content_right = verify_part_reversal(file_ori, file_sec, startIdx, endIdx);
        }    
    }else{
        cout<<"Invalid flag"<<endl;
        return 1;
    }
    
    cout<<"Whether file contents are correctly processed: "<<(content_right==true ? "Yes" : "No")<< endl;


    bool f_size = true;
    struct stat stat1, stat2;

    if (stat(file_ori, &stat1) != 0){
        cout<<"Error: Cannot access original file: "<< file_ori << endl;
        f_size = false;
    }
    else if (stat(file_sec, &stat2) != 0){
        cout<<"Error: Cannot access new file: "<< file_sec << endl;
        f_size = false;
    }
    else if(stat1.st_size != stat2.st_size){
        cout<<"Size mismatch - Original: "<< stat1.st_size<< " bytes, New: " << stat2.st_size << " bytes" << endl;
        f_size = false;
    }

    cout << "Both Files Sizes are Same: " << (f_size ? "Yes" : "No") << endl;
    
    
    cout<<endl;
    check_perm_file(file_sec, "new");
    cout<<endl;
    check_perm_file(file_ori, "old");
    cout<<endl;
    check_perm_file(dir_name, "directory");
    
    return 0;
}