#include <iostream>
#include <vector>
#include "ini.h"

using namespace std;

VB STVBv2 (std::string a);

VB STVB (std::string a) {
	bool negative = (a[0] == '-');
	if (negative) a.erase (0, 1);
	
	for (int i = 0; i < a.size(); i++) {
		char b = (int)a[i] - (int)'0';
		a[i] = b;
	}
	
	return STVBv2 (a);
}

VB STVBv2 (std::string a) {
	VB b;
	
	if (a.size() == 1 && (int)a[0] < 2) {
		b.push_back((int)a[0] == 1);
		return b;
	}
	
	else {
		string one, two;
		char o = 1, t = 2;
		one += o; two += t;
		
		b = STVBv2 (division (a, two, false));
		b.push_back(division(a, two, true) == one);
		return b;
	}
}

std::string VBTS (VB a, bool negative = false) {
	std::string b, add, two;
	char c = 0, ad = 1, t = 2;
	b += c; add += ad; two += t;
	
	
	for (int i = 0; i < a.size(); i++) {
		if (a[a.size() - 1 - i] == true) {
			b = addition (b, add);
		}
		
		add = multiplication (add, two);
	}
	
	for (int i = 0; i < b.size(); i++) {
		char g = (int)b[i] + (int)'0';
		b[i] = g;		
	}
	
	if (negative) b.insert (0, 1, '-'); 
	
	return b;
}

VB LLTVBv2 (long long a) {
	VB b;
	
	if (a < 2) {
		b.push_back (a);
		return b;
	}
	
	else {
		b = LLTVBv2 (a / 2);
		b.push_back (a % 2);
		return b;
	}
}

VB LLTVB (long long a) {
	if (a < 0) {
		bool negative = true;
		return LLTVBv2 (-a);
	}
	
	bool negative = false;
	return LLTVBv2 (a);
}

int main () {
	vector <bool> vec = LLTVB (-20);
	
	for (int i = 0; i < vec.size(); i++) {
		cout << vec[i];
	}
	
	cout << "\n" << VBTS (vec, true);
}
