module;
#include <iostream>
#include <string>
#include <regex>
#include <stdexcept>
using namespace std;
export module emailValidator;

bool isValidEmailRFC5322(const string& email) {
    // RFC 5321 practical length limits
    if (email.empty() || email.size() > 254)
        return false;

    size_t atPos = email.rfind('@');
    if (atPos == string::npos || atPos == 0 || atPos == email.size() - 1)
        return false;

    if (atPos > 64)                       // local-part max 64
        return false;
    if (email.size() - atPos - 1 > 255)   // domain max 255
        return false;
    static const regex pattern(
        R"(^(?:[a-zA-Z0-9!#$%&'*+/=?^_`{|}~-]+(?:\.[a-zA-Z0-9!#$%&'*+/=?^_`{|}~-]+)*|"(?:[\x01-\x08\x0b\x0c\x0e-\x1f\x21\x23-\x5b\x5d-\x7f]|\\[\x01-\x09\x0b\x0c\x0e-\x7f])*")@(?:(?:[a-zA-Z0-9](?:[a-zA-Z0-9-]*[a-zA-Z0-9])?\.)+[a-zA-Z0-9](?:[a-zA-Z0-9-]*[a-zA-Z0-9])?|\[(?:(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\.){3}(?:25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?|[a-zA-Z0-9-]*[a-zA-Z0-9]:(?:[\x01-\x08\x0b\x0c\x0e-\x1f\x21-\x5a\x53-\x7f]|\\[\x01-\x09\x0b\x0c\x0e-\x7f])+)\])$)",
        regex::ECMAScript | regex::icase
    );

    return regex_match(email, pattern);
};

export void isValidEmail(const string& email){
	if(!isValidEmailRFC5322(email)){
		throw invalid_argument("Invalid email address: "+email);
	};
};
