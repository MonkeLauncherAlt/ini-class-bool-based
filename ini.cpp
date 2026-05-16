#include "ini.h"

#include <iostream>

// ===================  INIS (string based ini) ========================


// ------====== constructors and other ======------


inis::inis (const long long a) {
	negative = false;
	if (a < 0) 
		negative = true;
	
	data = std::to_string(a);
	if (negative) data.erase(0, 1); 
	for (long long i = 0; i < data.size(); i++) {
		data[i] -= '0';
	}
	
	char x = 0;
	std::string g;
	g = x;
	if (data == g) negative = false;
	data = correct (data);
}

inis::inis (const std::string a) {
	data = a;
	
	negative = false;
	if (a[0] == '-') {
		negative = true;
		data.erase(0, 1);
	}
		
	
	for (long long i = 0; i < data.size(); i++) {
		data[i] -= '0';
	}
	
	char x = 0;
	std::string g;
	g = x;
	if (data == g) negative = false;
	data = correct (data);
	data = eraseFrontZeros (data);
}

inis::inis (const inis &a) {
	negative = a.negative;	
	data = a.data;
}

inis::inis () {
	char a = 0;
	data = a;
	negative = false;
}


void inis::setConvertedString (std::string a) {
	this -> data = a;
	
	char x = 0;
	std::string g;
	g = x;
	if (data == g) negative = false;
	data = correct (data);
}

std::string inis::getString () {
	std::string a;
	
	a = this -> data;
	for (long long i = 0; i < a.size(); i++) {
		a[i] += '0';
	}
	
	return a;
}

std::string inis::getConvertedString () {
	return this-> data;
}

bool inis::isNegative () {
	return negative;
}

void inis::setNegative (bool neg) {
	negative = neg;
	
	char x = 0;
	std::string g;
	g = x;
	if (data == g) negative = false;
	data = correct (data);
}


std::string correct (std::string a) {
	for (long long i = a.size() - 1; i >= 1; i--) {
		a[i - 1] += ((int)a[i] / 10);
		a[i] %= 10;
	}
	
	while ((int)a[0] > 9) {
		char b = (int)a[0] / 10;
		std::string c;
		c += b;
		
		a[0] %= 10;
		
		a.insert (0, c);
	}
	
	return a;
}

std::string eraseFrontZeros (std::string a) {
	
	char x = 0;
	std::string b;
	b = x;
	if (a == b) return a;
	
	while ((int)a[0] == 0 && a.size() > 1) 
		a.erase(0, 1);
		
	return a; 
}

long long inis::size () {
	return data.size();
}



// ------====== in/out-stream functions ======------


std::ostream& operator<< (std::ostream& os, inis a) {
	if (a.isNegative()) os << "-";
	os << a.getString ();
    return os;
}

std::istream& operator>> (std::istream& is, inis &a) {
	std::string b;
	is >> b;
	a = b;
	return is;
}



// ------====== calculating functions ======------


std::string addition (std::string a, std::string b) {
	if (b.size() > a.size()) std::swap (a, b);
	
	for (long long i = 1; i < b.size() + 1; i++)
		a[a.size() - i] += (int)b[b.size() - i];
	
	a = correct(a);
	
	return a;
}

std::string substraction (std::string a, std::string b) {
	
	if (a == b) {
		char x = 0;
		a = x;
		return a;
	}
	
	for (long long i = 0; i < a.size() - 1; i++) {
		if ((int)a[i + 1] == 0 && b[b.size() - (a.size() - i - 1)] != 0) {
			a[i] -= 1;
			a[i + 1] += 10;
		}
	}
	
	for (long long i = 1; i < b.size() + 1; i++) {
		if (a[a.size() - i] < b[b.size() - i]) {
			a[a.size() - i - 1] -= 1;
			a[a.size() - i] += 10;
		}
		
		a[a.size() - i] -= (int)b[b.size() - i];
	}
	
	a = correct (a);
	a = eraseFrontZeros (a);
	
	return a;
}

std::string multiplication (std::string a, std::string b) {
	if (a.size() < b.size()) std::swap (a, b);
	
	std::string returned;
	char x = 0;
	returned = x;
	
	for (long long i = 0; i < a.size() + b.size() - 2; i++) {
		returned += x;
	}
	
	for (long long i = 0; i < b.size(); i++) {
		for (long long j = 0; j < a.size(); j++) {
			returned[returned.size() - 1 - j - i] += ((int)a[a.size() - 1 - j] * (int)b[b.size() - 1 - i]);
		}
		
		returned = correct (returned);
	}
	
	return returned;
}

std::string division (std::string a, std::string b, bool mod) {
	std::string divided = "", modulo = "";
	
	int ile;
	char ileC;
	
	if (b.size() > a.size() || (a.size() == b.size() && b > a)) {
		
		modulo = a;
		char x = 0;
		divided = x;
		
		if (mod)
		return modulo;
	
		divided = eraseFrontZeros (divided);
		return divided;
	}
	
	for (long long i = 0; i < a.size(); i++) {
		modulo += a[i];
		ile = 0;
		
		while (modulo.size() > b.size() || (modulo.size() == b.size() && modulo > b) || modulo == b) {
			ile++;
			
			b = eraseFrontZeros (b);
			modulo = substraction (modulo, b);
			
		}
		
		ileC = ile;
		divided += ileC;
	}
	
	if (mod)
		return modulo;
	
	divided = eraseFrontZeros (divided);
	return divided;
}

bool inis::isEqual (inis a, inis b) {
	return (a.getConvertedString() == b.getConvertedString() && a.isNegative() == b.isNegative());
}

bool inis::isBigger (inis a, inis b) {
	if (a.isNegative() != b.isNegative()) 
		return (a.isNegative() < b.isNegative());
	
	else {
		if (!negative)
			return (a.getConvertedString().size() > b.getConvertedString().size() || (a.getConvertedString().size() == b.getConvertedString().size() && a.getConvertedString() > b.getConvertedString()));
		else 
			return (a.getConvertedString().size() < b.getConvertedString().size() || (a.getConvertedString().size() == b.getConvertedString().size() && a.getConvertedString() < b.getConvertedString()));
	}
		
}

bool inis::isSmaller (inis a, inis b) {
	if (a.isNegative() != b.isNegative()) 
		return (a.isNegative() > b.isNegative());
	
	else {
		if (!negative)
			return (a.getConvertedString().size() < b.getConvertedString().size() || (a.getConvertedString().size() == b.getConvertedString().size() && a.getConvertedString() < b.getConvertedString()));
		else
			return (a.getConvertedString().size() > b.getConvertedString().size() || (a.getConvertedString().size() == b.getConvertedString().size() && a.getConvertedString() > b.getConvertedString()));
	}
		
}



// ------====== pre functions ======------


inis inis::preAddition (inis a, inis b) {
	if (a.isNegative() == b.isNegative()) {
		a.setConvertedString (addition (a.getConvertedString(), b.getConvertedString()));
	}
	
	else {
		if (a.getConvertedString().size() < b.getConvertedString().size() || (a.getConvertedString().size() == b.getConvertedString().size() && a.getConvertedString() < b.getConvertedString())) {
			std::swap (a, b);
		}
		
		a.setConvertedString (substraction (a.getConvertedString(), b.getConvertedString()));
	}
	
	if (a.getString() == "0") negative = false;
	
	return a;
}

inis inis::preMultiplication (inis a, inis b) {
	a.setNegative((a.isNegative() != b.isNegative()));
	
	a.setConvertedString (multiplication (a.getConvertedString(), b.getConvertedString()));
	
	if (a.getString() == "0") negative = false;
	return a;
}

inis inis::preDivision (inis a, inis b) {
	a.setNegative ((a.isNegative() != b.isNegative()));
	
	a.setConvertedString (division (a.getConvertedString(), b.getConvertedString(), false));
	
	if (a.getString() == "0") negative = false;
	return a;
}

inis inis::preModulo (inis a, inis b) {	
	a.setConvertedString (division (a.getConvertedString(), b.getConvertedString(), true));
	
	if (a.getString() == "0") negative = false;
	return a;
}



// ------====== operators ======------


inis& inis::operator= (const long long a) {
	this -> negative = false;
	if (a < 0) 
		this -> negative = true;
	
	this -> data = std::to_string(a);
	if (negative) data.erase (0, 1);
	for (long long i = 0; i < data.size(); i++) {
		this -> data[i] -= '0';
	}
	
	return *this;
}

inis& inis::operator= (const std::string a) {
	this -> data = a;
	
	this -> negative = false;
	if (a[0] == '-') {
		this -> negative = true;
		this -> data.erase(0, 1);
	}
		
	for (long long i = 0; i < data.size(); i++) {
		this -> data[i] -= '0';
	}
	
	char x = 0;
	std::string g;
	g = x;
	if (data == g) negative = false;
	data = eraseFrontZeros (data);
	
	return *this;
}

inis& inis::operator= (inis a) {
	if (this != &a) {
		this -> data = a.getConvertedString();
		this -> negative = a.isNegative();
		
		return *this;
	}
}



inis inis::operator+ (long long a) {
	inis b (a);
	
	return preAddition (*this, b);
}

inis inis::operator+ (std::string a) {
	inis b (a);
	
	return preAddition (*this, b);
}

inis inis::operator+ (inis &b) {
	
	return preAddition (*this, b);
}



inis inis::operator- (long long a) {
	inis b (a);
	b.setNegative(!(b.isNegative()));
	
	return preAddition (*this, b);
}

inis inis::operator- (std::string a) {
	inis b (a);
	b.setNegative(!(b.isNegative()));
	
	return preAddition (*this, b);
}

inis inis::operator- (inis &b) {
	b.setNegative(!(b.isNegative()));
	
	return preAddition (*this, b);
}



inis inis::operator* (long long a) {
	inis b (a);
	
	return preMultiplication (*this, b);
}

inis inis::operator* (std::string a) {
	inis b(a);
	
	return preMultiplication (*this, b);
}

inis inis::operator* (inis &b) {
	
	return preMultiplication (*this, b);
}



inis inis::operator/ (long long a) {
	inis b (a);
	
	return preDivision (*this, b);
}

inis inis::operator/ (std::string a) {
	inis b(a);
	
	return preDivision (*this, b);
}

inis inis::operator/ (inis &b) {
	
	return preDivision (*this, b);
}



inis inis::operator% (long long a) {
	inis b (a);
	
	return preModulo (*this, b);
}

inis inis::operator% (std::string a) {
	inis b(a);
	
	return preModulo (*this, b);
}

inis inis::operator% (inis &b) {
	
	return preModulo (*this, b);
}



inis inis::operator+= (long long a) {
	inis b (a);
	
	*this = preAddition (*this, b);
	return *this;
}

inis inis::operator+= (std::string a) {
	inis b (a);
	
	*this = preAddition (*this, b);
	return *this;
}

inis inis::operator+= (inis &b) {
	
	*this = preAddition (*this, b);
	return *this;
}



inis inis::operator-= (long long a) {
	inis b (a);
	b.setNegative(!(b.isNegative()));
	
	*this = preAddition (*this, b);
	return *this;
}

inis inis::operator-= (std::string a) {
	inis b (a);
	b.setNegative(!(b.isNegative()));
	
	*this = preAddition (*this, b);
	return *this;
}

inis inis::operator-= (inis &b) {
	b.setNegative(!(b.isNegative()));
	
	*this = preAddition (*this, b);
	return *this;
}



inis inis::operator*= (long long a) {
	inis b (a);
	
	*this = preMultiplication (*this, b);
	return *this;
}

inis inis::operator*= (std::string a) {
	inis b(a);
	
	*this = preMultiplication (*this, b);
	return *this;
}

inis inis::operator*= (inis &b) {
	
	*this = preMultiplication (*this, b);
	return *this;
}



inis inis::operator/= (long long a) {
	inis b (a);
	
	*this = preDivision (*this, b);
	return *this;
}

inis inis::operator/= (std::string a) {
	inis b(a);
	
	*this = preDivision (*this, b);
	return *this;
}

inis inis::operator/= (inis &b) {
	
	*this = preDivision (*this, b);
	return *this;
}



inis inis::operator%= (long long a) {
	inis b (a);
	
	*this = preModulo (*this, b);
	return *this;
}

inis inis::operator%= (std::string a) {
	inis b(a);
	
	*this = preModulo (*this, b);
	return *this;
}

inis inis::operator%= (inis &b) {
	
	*this = preModulo (*this, b);
	return *this;
}



bool inis::operator== (const long long a) {
	inis b (a);
	return isEqual (*this, b);
}

bool inis::operator== (const std::string a) {
	inis b (a);
	return isEqual (*this, b);
}

bool inis::operator== (const inis &b) {
	return isEqual (*this, b);
}



bool inis::operator!= (const long long a) {
	inis b (a);
	return !(isEqual (*this, b));
}

bool inis::operator!= (const std::string a) {
	inis b (a);
	return !(isEqual (*this, b));
}

bool inis::operator!= (const inis &b) {
	return !(isEqual (*this, b));
}



bool inis::operator> (const long long a) {
	inis b (a);
	return isBigger (*this, b);
}

bool inis::operator> (const std::string a) {
	inis b (a);
	return isBigger (*this, b);
}

bool inis::operator> (const inis &b) {
	return isBigger (*this, b);
}



bool inis::operator>= (const long long a) {
	inis b (a);
	return (isBigger (*this, b) || isEqual (*this, b));
}

bool inis::operator>= (const std::string a) {
	inis b (a);
	return (isBigger (*this, b) || isEqual (*this, b));
}

bool inis::operator>= (const inis &b) {
	return (isBigger (*this, b) || isEqual (*this, b));
}



bool inis::operator< (const long long a) {
	inis b (a);
	return isSmaller (*this, b);
}

bool inis::operator< (const std::string a) {
	inis b (a);
	return isSmaller (*this, b);
}

bool inis::operator< (const inis &b) {
	return isSmaller (*this, b);
}



bool inis::operator<= (const long long a) {
	inis b (a);
	return (isSmaller (*this, b) || isEqual (*this, b));
}

bool inis::operator<= (const std::string a) {
	inis b (a);
	return (isSmaller (*this, b) || isEqual (*this, b));
}

bool inis::operator<= (const inis &b) {
	return (isSmaller (*this, b) || isEqual (*this, b));
}



inis inis::operator++ () {
	if (negative) {
		for (long long i = 0; i < data.size() - 1; i++) {
			if (data[i + 1] == 0) {
				data[i]--;
				data[i + 1] += 10;
			}
		}
		
		data[data.size() - 1]--;		
	}
	
	else
		data[data.size() - 1]++;
	
	char x = 0;
	std::string g;
	g = x;
	if (data == g) negative = false;
	data = correct (data);
	data = eraseFrontZeros (data);
	
	return *this;
}

inis inis::operator++ (int) {
	inis a = *this;
	
	if (negative) {
		for (long long i = 0; i < data.size() - 1; i++) {
			if (data[i + 1] == 0) {
				data[i]--;
				data[i + 1] += 10;
			}
		}
		
		data[data.size() - 1]--;		
	}
	
	else
		data[data.size() - 1]++;
	
	char x = 0;
	std::string g;
	g = x;
	if (data == g) negative = false;
	data = correct (data);
	data = eraseFrontZeros (data);
	
	return a;
}



inis inis::operator-- () {
	if (!negative) {
		
		if (getString() == "0") {
			data[0]++;
			negative = true;
		}
		
		else {
			for (long long i = 0; i < data.size() - 1; i++) {
				if (data[i + 1] == 0) {
					data[i]--;
					data[i + 1] += 10;
				}
			}
			
			data[data.size() - 1]--;
		}
				
	}
	
	else
		data[data.size() - 1]++;
		
	data = correct (data);
	data = eraseFrontZeros (data);
	
	return *this;
}

inis inis::operator-- (int) {
	inis a = *this;
	
	if (!negative) {
		
		if (getString() == "0") {
			data[0]++;
			negative = true;
		}
		
		else {
			for (long long i = 0; i < data.size() - 1; i++) {
				if (data[i + 1] == 0) {
					data[i]--;
					data[i + 1] += 10;
				}
			}
			
			data[data.size() - 1]--;
		}
				
	}
	
	else
		data[data.size() - 1]++;
		
	data = correct (data);
	data = eraseFrontZeros (data);
	
	return a;
}




// ===================  INI(tial D)  ========================

ini::ini () {
	data.push_back (false);
	negative = false;
	
	eraseFrontZeros ();
} 

ini::ini (const long long a); {
	data = LLTVB (a);
	
	eraseFrontZeros ();
}

ini::ini (const std::string a) {
	data = STVB (a);
	
	eraseFrontZeros ();
}

ini::ini (const VB a) {
	if (!a[0]) {
		data = a;
		negative = false;
	}
	
	else {
		for (int i = 0; i < a.size(); i++) data.push_back (!a[i]);
		negative = true;
	}
	
	eraseFrontZeros ();
}

ini::ini (const ini &a) {
	this -> data = a.getData();
	this -> negative = a.isNegative();
}


std::string ini::getString () {
	return VBTS (data, negative);
} 

bool ini::isNegative () {
	return negative;
}

VB ini::getData () {
	return data;
}

long long ini::size () {
	return data.size();
}


VB ini::eraseFrontZeros (VB a) {
	
}


// kansei dorifto
