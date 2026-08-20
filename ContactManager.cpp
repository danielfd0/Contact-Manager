#include <iostream>
#include <vector>
#include <unordered_map>
#include <memory>
#include <functional>
import contact;
using namespace std;

class ContactManager{
private:
	unordered_map<string, shared_ptr<Contact>> contactsById; //general storage: O(1) for searching
	unordered_map<string, vector<string>> groupIndex;       //for fast searching on top of group
	vector<shared_ptr<Contact>> searchCache;               //searching filters
public:
	void addContact(string, string, vector<string>, vector<string>, string, string);
	
	vector<shared_ptr<Contact>> search(			//search via predication
		function<bool (const Contact&)> predicate
	) const {
		vector<shared_ptr<Contact>> results;
		for(const auto& [id, contact]:contactsById){
			if(predicate(*contact)){
				results.push_back(contact);
			}
		} 
		return results;
	};
};

void ContactManager::addContact(string firstName, string lastName, vector<string> phoneNumbers, vector<string> emails, string address, string group){
	auto contact=make_shared<Contact>(
		move(firstName),
		move(lastName),
		move(phoneNumbers),
		move(emails),
		move(address),
		move(group)
	);
	contactsById[contact->getter_id()]=contact;
	groupIndex[contact->getter_group()].push_back(contact->getter_id());
};

int main(){
	vector<string> phone={"25"};
	vector<string> email={"daniel@gmail.com"};
	ContactManager M1;
	M1.addContact("dan", "finch", phone, email, "d", "g");
	return 0;
}
