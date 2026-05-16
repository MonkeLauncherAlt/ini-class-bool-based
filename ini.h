#ifndef INI_H
#define INI_H

#include <iostream>
#include <string>
#include <vector>

// hehe cuz ya know *VBucgz* HAHAHHAHAHEHKHHJVJBJSHGVHJVSGCHF
typedef std::vector <bool> VB;


class inis {
	public:
		// -----===== FUNctions ====-----
		
		
		// constructor(s)
		inis ();
		inis (const long long a);
		inis (const std::string a);
		inis (const inis &a);
		
		// return funcs
		std::string getString ();
		bool isNegative ();
		void setNegative (bool neg);
		void setConvertedString (std::string a);
		std::string getConvertedString ();
		long long size ();
		
		// editor funcs
		friend std::string correct (std::string a);
		friend std::string eraseFrontZeros (std::string a);
		
		
		// operators
		inis& operator= (const long long a);
		inis& operator= (const std::string a);
		inis& operator= (inis a);
		
		inis operator+ (long long a);
		inis operator+ (std::string a);
		inis operator+ (inis &b);
		
		inis operator- (long long a);
		inis operator- (std::string a);
		inis operator- (inis &b);
		
		inis operator* (long long a);
		inis operator* (std::string a);
		inis operator* (inis &b);
		
		inis operator/ (long long a);
		inis operator/ (std::string a);
		inis operator/ (inis &b);
		
		inis operator% (long long a);
		inis operator% (std::string a);
		inis operator% (inis &b);
		
		inis operator+= (long long a);
		inis operator+= (std::string a);
		inis operator+= (inis &b);
		
		inis operator-= (long long a);
		inis operator-= (std::string a);
		inis operator-= (inis &b);
		
		inis operator*= (long long a);
		inis operator*= (std::string a);
		inis operator*= (inis &b);
		
		inis operator/= (long long a);
		inis operator/= (std::string a);
		inis operator/= (inis &b);
		
		inis operator%= (long long a);
		inis operator%= (std::string a);
		inis operator%= (inis &b);
		
		bool operator== (const long long a);
		bool operator== (const std::string a);
		bool operator== (const inis &b);
		
		bool operator!= (const long long a);
		bool operator!= (const std::string a);
		bool operator!= (const inis &b);
		
		bool operator> (const long long a);
		bool operator> (const std::string a);
		bool operator> (const inis &b);
		
		bool operator>= (const long long a);
		bool operator>= (const std::string a);
		bool operator>= (const inis &b);
		
		bool operator< (const long long a);
		bool operator< (const std::string a);
		bool operator< (const inis &b);
		
		bool operator<= (const long long a);
		bool operator<= (const std::string a);
		bool operator<= (const inis &b);
		
		inis operator++ ();
		inis operator++ (int);
		
		inis operator-- ();
		inis operator-- (int);
		
		
		
		// printing
		friend std::ostream& operator<< (std::ostream& os, inis a);
		friend std::istream& operator>> (std::istream& is, inis &a);	
		
		
		
		// -----====== Varriables =====-----
		std::string data;
		bool negative;
		
	private:
		
		// calculating functions
		inis preAddition (inis a, inis b);
		inis preMultiplication (inis a, inis b);
		inis preDivision (inis a, inis b);
		inis preModulo (inis a, inis b);
		
		friend std::string addition (std::string a, std::string b);
		friend std::string substraction (std::string a, std::string b);
		friend std::string multiplication (std::string a, std::string b);
		friend std::string division (std::string a, std::string b, bool mod);
		
		bool isEqual (inis a, inis b);
		bool isBigger (inis a, inis b);
		bool isSmaller (inis a, inis b);
		
};

// this shit is needed for ini string conversion, that's why it's outside the inis ;)

	std::string addition (std::string a, std::string b);
	std::string substraction (std::string a, std::string b);
	std::string multiplication (std::string a, std::string b);
	std::string division (std::string a, std::string b, bool mod);
	
	std::string correct (std::string a);
	std::string eraseFrontZeros (std::string a);

///////////////////////////////////////////////////////////////
///
///             	   ATTENTION!		
///
///		When constructing an ini with bool vector, or ass-
///		igning it to a bool vector, if the first bool is 
/// 	true, it will turn the value to negative (like in u2)
///
///////////////////////////////////////////////////////////////

class ini {
	public:
		// -----===== Functions ====-----
		
		
		// constructor(s)
		ini ();
		ini (const long long a);
		ini (const std::string a);
		ini (const VB a);
		ini (const ini &a);
		
		// return funcs
		std::string getString ();
		bool isNegative ();
		VB getData ();
		long long size ();
		
		// editor funcs
		VB eraseFrontZeros (VB a);
		VB STVBv2 (std::string a);
		VB STVB (std::string a);
		VB LLTVB (long long a);
		std::string VBTS (VB a, bool negative = false);
		
		void setData (VB a);
		void setNegative (bool neg);
		
		
		// operators
		ini& operator= (const long long a);
		ini& operator= (const std::string a);
		ini& operator= (const VB a);
		ini& operator= (ini a);
		
		ini operator+ (long long a);
		ini operator+ (std::string a);
		ini operator+ (VB a);
		ini operator+ (ini &b);
		
		ini operator- (long long a);
		ini operator- (std::string a);
		ini operator- (VB a);
		ini operator- (ini &b);
		
		ini operator* (long long a);
		ini operator* (std::string a);
		ini operator* (VB a);
		ini operator* (ini &b);
		
		ini operator/ (long long a);
		ini operator/ (std::string a);
		ini operator/ (VB a);
		ini operator/ (ini &b);
		
		ini operator% (long long a);
		ini operator% (std::string a);
		ini operator% (VB a);
		ini operator% (ini &b);
		
		ini operator+= (long long a);
		ini operator+= (std::string a);
		ini operator+= (VB a);
		ini operator+= (ini &b);
		
		ini operator-= (long long a);
		ini operator-= (std::string a);
		ini operator-= (VB a);
		ini operator-= (ini &b);
		
		ini operator*= (long long a);
		ini operator*= (std::string a);
		ini operator*= (VB a);
		ini operator*= (ini &b);
		
		ini operator/= (long long a);
		ini operator/= (std::string a);
		ini operator/= (VB a);
		ini operator/= (ini &b);
		
		ini operator%= (long long a);
		ini operator%= (std::string a);
		ini operator%= (VB a);
		ini operator%= (ini &b);
		
		bool operator== (const long long a);
		bool operator== (const std::string a);
		bool operator== (const VB a);
		bool operator== (const ini &b);
		
		bool operator!= (const long long a);
		bool operator!= (const std::string a);
		bool operator!= (const VB a);
		bool operator!= (const ini &b);
		
		bool operator> (const long long a);
		bool operator> (const std::string a);
		bool operator> (const VB a);
		bool operator> (const ini &b);
		
		bool operator>= (const long long a);
		bool operator>= (const std::string a);
		bool operator>= (const VB a);
		bool operator>= (const ini &b);
		
		bool operator< (const long long a);
		bool operator< (const std::string a);
		bool operator< (const VB a);
		bool operator< (const ini &b);
		
		bool operator<= (const long long a);
		bool operator<= (const std::string a);
		bool operator<= (const VB a);
		bool operator<= (const ini &b);
		
		ini operator++ ();
		ini operator++ (int);
		
		ini operator-- ();
		ini operator-- (int);
		
		
		
		// printing
		friend std::ostream& operator<< (std::ostream& os, ini a);
		friend std::istream& operator>> (std::istream& is, ini &a);
		
	private:
		
		// -----====== Varriables =====-----
		VB data;
		bool negative;
		
		// calculating functions
		ini preAddition (ini a, ini b);
		ini preMultiplication (ini a, ini b);
		ini preDivision (ini a, ini b);
		ini preModulo (ini a, ini b);
		
		VB addition (VB a, VB b);
		VB substraction (VB a, VB b);
		VB multiplication (VB a, VB b);
		VB division (VB a, VB b, bool mod);
		
		bool isEqual (ini a, ini b);
		bool isBigger (ini a, ini b);
		bool isSmaller (ini a, ini b);
};


std::ostream& operator<< (std::ostream& os, inis a);
std::istream& operator>> (std::istream& is, inis &a);

std::ostream& operator<< (std::ostream& os, ini a);
std::istream& operator>> (std::istream& is, ini &a);

#endif
