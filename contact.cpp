module;
#include <iostream>
#include <string>
#include <vector>
#include <chrono>
import emailValidator;
using namespace std;
export module contact;

export class Contact{
private:
	string id;
	string firstName;
	string lastName;
	vector<string> phoneNumbers;
	vector<string> emails;
	string address;
	string group;
	chrono::system_clock::time_point createdAt;
public:
	//Contact();
	Contact(string, string, vector<string>, vector<string>, string, string);	
	string firstNameEdit(const string&);
	string lastNameEdit(const string&);
	string phoneEdit(int, const string&);
	string emailEdit(int, const string&);
	string addressEdit(const string&);
	string groupEdit(const string&);
	string phoneAdding(const string&);
	string emailAdding(const string&);
	string getter_id();
	string getter_group();
	string get_fullName();
};

Contact::Contact(string fName, string lName, vector<string> pNumbers, vector<string> mails, string addr, string g): firstName(move(fName)), lastName(move(lName)), phoneNumbers(move(pNumbers)), emails(move(mails)), address(move(addr)), group(move(g)){
	for(const auto& email: emails){
	        try{
			isValidEmail(email);
		}
		catch(const exception& e){
			cerr<<"warning: "<<string(e.what())<<endl;
			throw runtime_error("cannot create a contact with invalid email");
			break;
		};
	};
	createdAt=chrono::system_clock::now();
	id=to_string(
		chrono::duration_cast<chrono::milliseconds>(
			createdAt.time_since_epoch()
		).count()
	);	
};

string Contact::firstNameEdit(const string& newfName){
	firstName=newfName;
	return "firstname updated";
};

string Contact::lastNameEdit(const string& newlName){
	lastName=newlName;
	return "lastname updated";
};

string Contact::phoneEdit(int pos, const string& newPhone){
	for (auto i = begin(phoneNumbers); i!=end(phoneNumbers);i++){
		if(*i==newPhone){
			return "this phone number has been added!!";
		};
	};	
	try{
		phoneNumbers.at(pos)=newPhone;
	}
	catch(const out_of_range& e){
		return string(e.what());
	};
	return "phone number edited";
};

string Contact::emailEdit(int pos, const string& newEmail){
	for(auto i=begin(emails);i!=end(emails);i++){
		if(*i==newEmail){
			return "this emaill address has been added!!";
		};
	};	
	try{
		isValidEmail(newEmail);
		emails.at(pos)=newEmail;
	}
	catch(const out_of_range& e){
		return string(e.what());
	};
	return "email address edited";
};

string Contact::addressEdit(const string& newAddress){
	address=newAddress;
	return "address updated";
};

string Contact::groupEdit(const string& newGroup){
	return "Group updated";
};

string Contact::phoneAdding(const string& newPhone){
	for(auto i=begin(phoneNumbers); i!=end(phoneNumbers);i++){
		if(*i==newPhone){
			return "this phone number has been added!!";
		};
	};
	phoneNumbers.push_back(newPhone);
	return "phone number added";
};

string Contact::emailAdding(const string& newEmail){
	for(auto i=begin(emails); i!=end(emails); i++){
		if(*i==newEmail){
			return "this email address has been added!!";
		};
	};
	emails.push_back(newEmail);
	return "email address added";
};

string Contact::getter_id(){
	return id;
};

string Contact::getter_group(){
	return group;
};

string Contact::get_fullName(){
	return firstName+" "+lastName;
};
