#include <iostream>
#include <fstream>
#include <cstring>
#include <limits>
#include <cstdio>

using namespace std;

struct Student{
int id;
char fullname[50];
float marks;
};

string getGrade(float marks){
if(marks>=90) return "A+";
if(marks>=85) return "A";
if(marks>=80) return "A-";
if(marks>=75) return "B+";
if(marks>=70) return "B";
if(marks>=65) return "B-";
if(marks>=60) return "C+";
if(marks>=55) return "C-";
if(marks>=50) return "C";
if(marks>=40) return "D";
return "F";
}

void addStudent(){
ofstream file("students.txt",ios::app);

Student s;

cout<<"enter id:";
cin>>s.id;

cin.ignore(numeric_limits<streamsize>::max(),'\n');

cout<<"enter name:";
cin.getline(s.fullname,50);

cout<<"enter marks:";
cin>>s.marks;

file<<s.id<<"|"<<s.fullname<<"|"<<s.marks<<"|"<<getGrade(s.marks)<<endl;

file.close();

cout<<"added\n";
}

void displayStudents(){
ifstream file("students.txt");

string line;

cout<<"students list\n";

while(getline(file,line)){
cout<<line<<endl;
}

file.close();
}

void searchStudent(int id){
ifstream file("students.txt");

string line;
string key=to_string(id)+"|";

int found=0;

while(getline(file,line)){
if(line.find(key)==0){
cout<<line<<endl;
found=1;
break;
}
}

file.close();

if(found==0){
cout<<"not found\n";
}
}

void updateStudent(int id){
ifstream file("students.txt");
ofstream temp("temp.txt");

string line;
string key=to_string(id)+"|";
int found=0;

Student s;

while(getline(file,line)){
if(line.find(key)==0){

cout<<"enter new name:";
cin.ignore(numeric_limits<streamsize>::max(),'\n');
cin.getline(s.fullname,50);

cout<<"enter new marks:";
cin>>s.marks;

temp<<id<<"|"<<s.fullname<<"|"<<s.marks<<"|"<<getGrade(s.marks)<<endl;

found=1;
}
else{
temp<<line<<endl;
}
}

file.close();
temp.close();

remove("students.txt");
rename("temp.txt","students.txt");

if(found==1) cout<<"updated\n";
else cout<<"not found\n";
}

void deleteStudent(int id){
ifstream file("students.txt");
ofstream temp("temp.txt");

string line;
string key=to_string(id)+"|";
int found=0;

while(getline(file,line)){
if(line.find(key)==0){
found=1;
continue;
}
temp<<line<<endl;
}

file.close();
temp.close();

remove("students.txt");
rename("temp.txt","students.txt");

if(found==1) cout<<"deleted\n";
else cout<<"not found\n";
}

int main(){
int choice,id;

do{
cout<<"1 add\n2 display\n3 search\n4 update\n5 delete\n6 exit\n";
cout<<"enter:";
cin>>choice;

if(choice==1) addStudent();
else if(choice==2) displayStudents();
else if(choice==3){
cout<<"id:";
cin>>id;
searchStudent(id);
}
else if(choice==4){
cout<<"id:";
cin>>id;
updateStudent(id);
}
else if(choice==5){
cout<<"id:";
cin>>id;
deleteStudent(id);
}
else if(choice==6){
cout<<"exit\n";
}
else{
cout<<"wrong\n";
}

}while(choice!=6);

return 0;
}