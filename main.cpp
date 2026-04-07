#include <iostream>
#include <string>
#include <sstream>
#include <stdint.h>

#include "Patient.h"
#include "PriorityQueue.h"

using namespace std;

int main() {
	PriorityQueue<Patient> patientQueue(10);
	string line;
	while(getline(cin, line)) 
	{
		char ch=line[0];
		if(ch=='+')
		{
			Patient p;
			uint32_t priority;
			stringstream ss(line.substr(2));
			int ageInt;
			ss>>p.lastName>>p.firstName>>ageInt>>p.gender>>priority;
			p.age=ageInt;
			patientQueue.push(p, priority);
		}
		else if(ch=='-') 
		{
			if(!patientQueue.empty()) 
			{
				Patient p=patientQueue.pop();
				cout<<p.lastName<<" "<<p.firstName<<" "<<p.age<<" "<<p.gender<<endl;
			}
		} 
		else if(ch=='*')
		{
			break;
		}
	}
	return 0;

}