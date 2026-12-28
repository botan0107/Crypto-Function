#include <iostream>
#include "SHA256.hpp"
int main(){
    unsigned char in[5] = {'h','e','l','l','o'};
    unsigned char out[32];
    sha256(in, 5, out);
    for (int i = 0; i < 32; i++)
        printf("%x", out[i]);
}
