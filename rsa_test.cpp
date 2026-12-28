#include <iostream>
#include "RSA.hpp"
int main() {
	long long p = 65537;
	long long q = 2;
	long long e = gen_pub(p,q);
	long long d = gen_prv(p,q,e);
	long long  N = p * q;
	long long M = 12345;
	long long C=encryption(M,e,N);
	long long p_M = decryption(C, d, N);
	
	std::cout << "M: " << M;
	std::cout << "\nC: " << C << "\n";
	std::cout << "e: " << e << "\nd: " << d << "\nDecryto: " << p_M;
}
