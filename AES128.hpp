unsigned char GFMul(unsigned char a, unsigned char b){
    unsigned char  pos[8]={0};
    const unsigned char origin=a;
    for(int i=0;i<8;i++){
        a=origin;
        if((b>>(1*i))&1){ //비트가1
            if(i==0){
                pos[i]=a;
                continue;
            }
            for(int j=0;j<i;j++){
                if((a&0x80)==0x80){  //맨앞비트가1
                    a=(a<<1)^0x1b;
                    pos[i]=(a);
                }
                else{
                    a=a<<1;
                    pos[i]=(a);
                }
            }
        }
    }
    unsigned char res=0;
    for(unsigned char c:pos){
        if(c!=0)
            res^=c;
    }
    return res;
}
unsigned char GFInverse(unsigned char a){
    if(a==0)
        return 0;
    for(int i=0;i<=255;i++){
        if(GFMul(a,i)==1)
            return static_cast<unsigned char>(i);
    }
}
unsigned char RotByte(unsigned char a, int n) {
return (a << n) | (a >> (8 - n));
}
void GenerateSBox(unsigned char sbox[256]){
    unsigned char x=0;
    for(int i=0;i<=255;i++){
        x=GFInverse(i);
        sbox[i]=x^RotByte(x,1)^RotByte(x,2)^RotByte(x,3)^RotByte(x,4)^0x63;
    }
}
void SubBytes(unsigned char state[4][4], unsigned char sbox[256]){
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
           state[i][j]=sbox[state[i][j]];
        }
    }
}
void move_state(unsigned char state[4][4],int row){
    unsigned char x;
    x=state[row][3];
    state[row][3]=state[row][0];
    state[row][0]=state[row][1];
    state[row][1]=state[row][2];
    state[row][2]=x;
}
void ShiftRows(unsigned char state[4][4]){
    unsigned char x,y;
    for(int i=1;i<4;i++){
        for(int j=0;j<i;j++){
            move_state(state,i);
        }
    }
}
unsigned char Xtime(unsigned char a){
    if(1==(1&(a>>7)))
        return (a<<1)^0x1b;
        
    else
        return a<<1;
}
void MixColumns(unsigned char state[4][4]) {
    for (int col = 0; col < 4; col++) {
        unsigned char c0 = state[0][col];
        unsigned char c1 = state[1][col];
        unsigned char c2 = state[2][col];
        unsigned char c3 = state[3][col];
        state[0][col] = Xtime(c0) ^ GFMul(3, c1) ^ c2 ^ c3;
        state[1][col] = c0 ^ Xtime(c1) ^ GFMul(3, c2) ^ c3;
        state[2][col] = c0 ^ c1 ^ Xtime(c2) ^ GFMul(3, c3);
        state[3][col] = GFMul(3, c0) ^ c1 ^ c2 ^ Xtime(c3);
    }
}
void AddRoundKey(unsigned char state[4][4],unsigned char roundKey[4][4]){
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            state[i][j] ^= roundKey[i][j];
        }
    }
}
void RotWord(unsigned char word[4]){
    unsigned char x;
    x=word[3];
    word[3]=word[0];
    word[0]=word[1];
    word[1]=word[2];
    word[2]=x;
}
void SubWord(unsigned char word[4], unsigned char sbox[256]){
    for(int i=0; i<4; i++){
        word[i] = sbox[word[i]];
    }
}
void KeyExpansion(unsigned char key[16],unsigned char roundKeys[11][4][4], unsigned char sbox[256]) {
    const unsigned char rcon[11] = {
        0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36
    };
    unsigned char w[44][4];
    //0-3 워드 
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            w[i][j] = key[i * 4 + j];
        }
    }

    // 4~43 워드
    for (int i = 4; i < 44; i++) {
        unsigned char temp[4];
        for (int j = 0; j < 4; j++) {
            temp[j] = w[i - 1][j];
        }

        if (i % 4 == 0) {
            RotWord(temp);
            SubWord(temp, sbox);
            temp[0] ^= rcon[i / 4];
        }

        for (int j = 0; j < 4; j++) {
            w[i][j] = static_cast<unsigned char>(w[i - 4][j] ^ temp[j]);
        }
    }

    // 44개 워드를 roundKeys 형태로 배치
    int point=0;
    for (int r = 0; r < 11; r++) {
        for (int c = 0; c < 4; c++) {
            for(int row=0;row<4;row++){
                roundKeys[r][row][c]=w[point][row];
            }
            point++;
        }
    }
}
void InvSubBytes(unsigned char state[4][4], unsigned char invSbox[256]) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            state[i][j] = invSbox[state[i][j]];
        }
    }
}
void InvShiftRows(unsigned char state[4][4]) {
    for (int i = 1; i < 4; i++) {
        for (int j = 0; j < i; j++) {
            unsigned char x = state[i][0];
            state[i][0] = state[i][3];
            state[i][3] = state[i][2];
            state[i][2] = state[i][1];
            state[i][1] = x;
        }
    }
}
void InvMixColumns(unsigned char state[4][4]) {
    for (int col = 0; col < 4; col++) {
        unsigned char c0 = state[0][col];
        unsigned char c1 = state[1][col];
        unsigned char c2 = state[2][col];
        unsigned char c3 = state[3][col];
        state[0][col] = GFMul(0x0E, c0) ^ GFMul(0x0B, c1) ^ GFMul(0x0D, c2) ^ GFMul(0x09, c3);
        state[1][col] = GFMul(0x09, c0) ^ GFMul(0x0E, c1) ^ GFMul(0x0B, c2) ^ GFMul(0x0D, c3);
        state[2][col] = GFMul(0x0D, c0) ^ GFMul(0x09, c1) ^ GFMul(0x0E, c2) ^ GFMul(0x0B, c3);
        state[3][col] = GFMul(0x0B, c0) ^ GFMul(0x0D, c1) ^ GFMul(0x09, c2) ^ GFMul(0x0E, c3);
    }
}
void GenerateInvSBox(unsigned char sbox[256], unsigned char invSbox[256]) {
    for (int i = 0; i < 256; i++) {
        invSbox[sbox[i]] = static_cast<unsigned char>(i);
    }
}
void Decrypt(unsigned char ciphertext[16],unsigned char key[16],unsigned char plaintext[16]) {
    unsigned char state[4][4];
    unsigned char sbox[256];
    unsigned char invSbox[256];
    unsigned char roundKeys[11][4][4];
    GenerateSBox(sbox);
    GenerateInvSBox(sbox, invSbox);
    KeyExpansion(key, roundKeys, sbox);
    // 암호문을 State에 저장
    for (int i = 0; i < 16; i++) {
        state[i % 4][i / 4] = ciphertext[i];
    }
    AddRoundKey(state, roundKeys[10]);
    
    for (int round = 9; round >= 1; round--) {
        InvShiftRows(state);
        InvSubBytes(state, invSbox);
        AddRoundKey(state, roundKeys[round]);
        InvMixColumns(state);
    }
    
    InvShiftRows(state);
    InvSubBytes(state, invSbox);
    AddRoundKey(state, roundKeys[0]);

    for (int i = 0; i < 16; i++) {
        plaintext[i] = state[i % 4][i / 4];
    }
}
