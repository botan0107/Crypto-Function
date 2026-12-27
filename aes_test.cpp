#include<iostream>
#include<cstdio>
#include "AES128.hpp"
int main() {
    unsigned char plaintext[16] = {
        0x00, 0x11, 0x22, 0x33,
        0x44, 0x55, 0x66, 0x77,
        0x88, 0x99, 0xAA, 0xBB,
        0xCC, 0xDD, 0xEE, 0xFF
    };
    std::cout<<"plaintext: ";
    for (int i = 0; i < 16; i++) {
        printf("%x",plaintext[i]);
    }
    std::cout<<"\n";
    unsigned char key[16] = {
        0x00, 0x01, 0x02, 0x03,
        0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0A, 0x0B,
        0x0C, 0x0D, 0x0E, 0x0F
    };

    unsigned char ciphertext[16];

    unsigned char sbox[256];
    unsigned char roundKeys[11][4][4];
    unsigned char state[4][4];

    GenerateSBox(sbox);
    KeyExpansion(key, roundKeys, sbox);

    // 평문을 State에 저장
    for (int i = 0; i < 16; i++) {
        state[i % 4][i / 4] = plaintext[i];
    }

    // 초기 라운드
    AddRoundKey(state, roundKeys[0]);

    // 1~9라운드
    for (int round = 1; round <= 9; round++) {
        SubBytes(state, sbox);
        ShiftRows(state);
        MixColumns(state);
        AddRoundKey(state, roundKeys[round]);
    }

    // 마지막 10라운드
    SubBytes(state, sbox);
    ShiftRows(state);
    AddRoundKey(state, roundKeys[10]);

    // 암호문 추출
    for (int i = 0; i < 16; i++) {
        ciphertext[i] = state[i % 4][i / 4];
    }

    // 결과 출력
    std::cout << "Ciphertext: ";

    for (int i = 0; i < 16; i++) {
        printf("%x",ciphertext[i]);
    }
    Decrypt(ciphertext,key,plaintext);
    std::cout<<"\ndecryptotext: ";
    for (int i = 0; i < 16; i++) {
        printf("%x",plaintext[i]);
    }
}
