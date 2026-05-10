#include <iostream>
#include <string>
using namespace std;
struct Semesters {
    string name;
    string grades[10];
    int credit_hours[10];
    int course_count;
    float GPA;
};

float get_grade_value(string grade){
    if(grade== "A"|| grade == "A+"){ return 4.0;}
    else if (grade == "A-") {return 3.7;}
    else if (grade == "B+") {return 3.3;}
    else if (grade == "B") {return 3.0;}
    else if (grade == "B-") {return 2.7;}
    else if (grade == "C+") {return 2.3;}
    else if (grade == "C") {return 2.0;}
    else if (grade == "C-") {return 1.7;}
    else if (grade == "D+") {return 1.3;}
    else if (grade == "D") {return 1.0;}
    else if (grade == "D-") {return 0.7;}
    else {return 0.0;}}
    
float calculate_gpa(Semesters semester){
    float total_quality_points=0;
    float total_credit_hours=0;
    
    for (int i=0;i< semester.course_count;i++){
        float grade_point_value=get_grade_value(semester.grades[i]);
        total_quality_points+=grade_point_value*semester.credit_hours[i];
        total_credit_hours+=semester.credit_hours[i];
    }
    
    float GPA=total_quality_points/total_credit_hours;
    return GPA;}
        
int main(){
    float overall_points=0;
    int overall_credits=0;
    
    cout << "Welcome To GPA Calculator!" << endl ;
    
    int semester_count;
    while (true){
        cout << "how many semesters are you going to add? ";
        if (cin >> semester_count && semester_count >0 ){
            break;
        }
        cout << "Invalid input. " << endl;
        cout << "Please enter a positive number: " << endl;
        cin.clear();
        cin.ignore(100,'\n');
    }
    cin.ignore();
    
    Semesters semester[semester_count];
    
    for (int i=0;i<semester_count;i++){
        cout << "SEMESTER " << (i+1) << endl ;
        cout << "Enter semester name (e.g. fall 2025): ";
        getline (cin,semester[i].name);
        
        while (true) {
            cout << "Enter number of courses in " << semester[i].name << ": ";
            if (cin >> semester[i].course_count && semester[i].course_count > 0){
                break;}
            cout << "Invalid input. " << endl;
            cout << "Please enter a positive number: " << endl;
            cin.clear();
            cin.ignore(100,'\n');}
        
        cin.ignore();
        
        for(int j=0;j<semester[i].course_count;j++){
            cout << "COURSE " << (j + 1) << endl;
            cout << "enter grade (e.g A+,A-,D): ";
            cin >> semester[i].grades[j];
            
            while (true) {
            cout << "enter credit hour: ";
            if (cin >> semester[i].credit_hours[j] && semester[i].credit_hours[j]>0){
                break;}
            cout << "Invalid input. " << endl;
            cout << "Please enter a positive number: " << endl;
            cin.clear();
            cin.ignore(100,'\n');
            }
        }
        
    semester[i].GPA=calculate_gpa(semester[i]);
    
    for (int j=0;j<semester[i].course_count;j++){
        float grade_point=get_grade_value(semester[i].grades[j]);
        overall_points+=grade_point*semester[i].credit_hours[j];
        overall_credits+=semester[i].credit_hours[j];
    }
    cin.ignore();
    }
    
    cout << "----- GPA By Semester ----- " << endl;
    for(int i=0;i<semester_count;i++){
        float rounded_GPA=static_cast<int>(semester[i].GPA*100 + 0.5)/100.0;
        cout << semester[i].name <<": "<< rounded_GPA <<endl;
    }
    cout << "----- Accumulative GPA ----- " <<endl;
    float aGPA=overall_points/overall_credits;
    float rounded_aGPA=static_cast<int>(aGPA*100 + 0.5)/100.0;
    cout << "accumulative GPA: " << aGPA << endl;
    
    string response;
    cout << "Would you like to retrieve data for a certain semester? (yes/no) "<< endl;
    cin >> response;
    cin.ignore();
    while(response == "yes" || response == "YES"){
        string semester_name;
        
        cout << "enter name of the semester you want to retrieve: ";
        getline(cin,semester_name);
        
        bool found=false;
        
        for(int i=0;i<semester_count;i++){
            if(semester_name==semester[i].name){
                found=true;
                cout << semester[i].name << " deatils: " << endl ;
                for(int j=0;j<semester[i].course_count;j++){
                cout << "Grade " << (j+1) << ": " << semester[i].grades[j] << endl;
                cout << "credit hour " << (j+1) <<": " << semester[i].credit_hours[j]<< endl;}}
            } if(!found){cout << "semester name not found " << endl;}
                
            cout << "Would you like to retrieve data for a another semester? (yes/no) "<< endl;
            cin >> response;    
            cin.ignore();
        } cout << "Thank you for using GPA calculator "; 
    return 0;
}