#include <iostream>
#include <cstdio>
#include <cstdint>
#include <arpa/inet.h>
using namespace std;

bool read_file(char* path, uint32_t& out_value){
    FILE* fp = fopen(path, "rb");
    if(fp == nullptr){
        cerr << "Faild to open file.\n";
        return false;
    }
    uint32_t byte = 0;;
    if (fread(&byte, sizeof(byte), 1, fp) != 1) {
        cerr << "Failed to read file\n";
        fclose(fp);
        return false;
    }
    fclose(fp);
    out_value = ntohl(byte);
    return true;
}
void print_value(uint32_t value){
    printf("%u(0x%08x)", value, value);
    return;
}

int main(int argc, char* argv[]) {
    uint32_t sum = 0;
    if (argc < 2) {
        cerr << "Usage: ./sum-nbo file1_path file2_path...\n";
        return 1;
    }
    else {
        for(int i = 1; i < argc; i++){
            uint32_t value = 0;
            if(!read_file(argv[i], value)) {    
                return 1;
            }
            
            print_value(value);
            sum += value;
            if(i == argc - 1) printf(" = ");
            else printf(" + ");
        }
    }
    print_value(sum);
    printf("\n");
    return 0;
}