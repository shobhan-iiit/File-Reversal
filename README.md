Part 1 : For 2025201043_A1_Q1.cpp


Command Line Usage

To execute for flag 0
$ g++ 2025201043_A1_Q1.cpp
$ ./a.out <input file> 0 <block size>

To execute for flag 1
$ g++ 2025201043_A1_Q1.cpp
$ ./a.out <input file> 1

To execute for flag 2
$ g++ 2025201043_A1_Q1.cpp
$ ./a.out <input file> 2 <start index> <end index>


Function Description :-

1) A simple work through for each function description

      rev_fun(char* buffer, long long size)

        the main purpose is to reverse the contents of a memory buffer in-place.
  
      prog_print(long long current, long long total)
        
        the sole purpose is to display percentage progress in the terminal .
        
      block_reversal(const char* in_file, char* outputFile, long long giv_bl_size)

        Aim is to reverse the file in chunks of giv_bl_size bytes.Process is to be repeated until EOF.
       
      full_reversal(const char* in_file, char* outputFile)
        It successfully reverses the entire file in a memory-efficient way by reading from end to start.

      partial_reversal(const char* in_file, char* outputFile, long long st_idx, long long ed_idx)
        this function reverses only the file’s contents outside the given byte range [st_idx, ed_idx].
        Logic is as follows:
        Part 1: Reverse bytes before st_idx.
        Part 2: Copy bytes [st_idx, ed_idx] unchanged.
        Part 3: Reverse bytes after ed_idx.
  

      Various edge cases were tried to handled such as : Empty files,Invalid block sizes or indices,Non-existent input files,Partial reversal with invalid range,File permission errors.


      The main function checks for various cases 
      1) argc must be between 3 and 5 {blockreversal->4  , fullfilereversal->3 , partialrangereversal->5}
      2) If the directory with same name already exist then that is also taken care.
       







Part 2 : For 2025201043_A1_Q2.cpp


Command Line Usage

To execute for flag 0
$ g++ 2025201043_A1_Q2.cpp
$ ./a.out Assignment1/0_<input file> <input file> Assignment1 0 <block size>

To execute for flag 1
$ g++ 2025201043_A1_Q2.cpp
$ ./a.out Assignment1/1_<input file> <input file> Assignment1 1

To execute for flag 2
$ g++ 2025201043_A1_Q2.cpp
$ ./a.out Assignment1/2_<input file> <input file> Assignment1 2 <start index> <end index>


Function Description :-

1) A simple work through for each function description

         dir_exist(const char* dirname)
                Checks whether a given directory exists. it employs a method `stat()` and confirms if the path is a directory (`S_ISDIR`).

         reverse_cont(char* buffer, int size)  
                reverses the contents of a memory buffer in-place.we use two-pointer swapping from start to end.

         print_st(const char* entity, const char* permit, bool has_perm) 
                prints for each specific entity (User, Group, Others) has a certain permission (read/write/execute) on a file or directory.

         check_perm_file(const char* filepath, const char* fileType)  
                Shows all permission details (read/write/execute) for User, Group, and Others for a given file or directory.

         verify_block_reversal(const char* oldFile, const char* newFile, int blockSize) 
                verifies if the new file is a block-wise reversed version of the original file.  

         verify_full_reversal(const char* currfile, const char* newfile)  
                Verifies if the new file is a full reversal of the original file.  

         verify_part_reversal(const char* currfile, const char* newfile, long long st_idx, long long ed_idx)  
                st_idx -> start index 
                ed_idx -> end index

                Verifies if only parts of the file outside the byte range `[st_idx, ed_idx]` are reversed, while the range itself is left unchanged.  
                Logic:  
                    Part 1: reverse bytes before `st_idx`.  
                    Part 2: compare bytes `[st_idx, ed_idx]` as-is.  
                    Part 3: reverse bytes after `ed_idx`.



