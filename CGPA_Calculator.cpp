#include<iostream>
#include<vector>
#include<iomanip>  
#include<fstream>  

using namespace std;

class Course {
public:
    string name;
    double marks;
    double credit;

    
    Course(string n, double m, double c) : name(n), marks(m), credit(c)
     {
        while (name.empty()) {
            cout << "Please enter the course name." << endl;
            cin >> name;
        }
        while (marks < 0 || marks > 100) {
            cout << "Invalid marks. Enter marks between 0 to 100." << endl;
            cin >> marks;
        }
        while (credit <= 0) {
            cout << "Invalid credit. Credit must be greater than 0." << endl;
            cin >> credit;
        }
    }

    
    string getGradeletter() const {
        if (marks >= 80) return "A+";
        else if (marks >= 75) return "A";
        else if (marks >= 70) return "A-";
        else if (marks >= 65) return "B+";
        else if (marks >= 60) return "B";
        else if (marks >= 55) return "B-";
        else if (marks >= 50) return "C";
        else if (marks >= 45) return "C-";
        else if (marks >= 40) return "D";
        else return "F";
    }

    double getGradepoint() const {
        if (marks >= 80) return 4.00;
        else if (marks >= 75) return 3.75;
        else if (marks >= 70) return 3.50;
        else if (marks >= 65) return 3.25;
        else if (marks >= 60) return 3.00;
        else if (marks >= 55) return 2.75;
        else if (marks >= 50) return 2.50;
        else if (marks >= 45) return 2.25;
        else if (marks >= 40) return 2.00;
        else return 0.00;
    }
};

class Student {
private:
    string name;
    int roll;
    vector<Course> courses;

public:
  
    Student(string n, int r) : name(n), roll(r) {}

    
    void addCourse(const Course& course) {
        courses.push_back(course);
    }

   
    void InputDetails() {
        cout << "Enter student's name: ";
        getline(cin, name);
        cout << "Enter student's roll: ";
        cin >> roll;
        cout<<endl;

        int numCourses;
        cout << "Enter number of courses: ";
        cin >> numCourses;
        cout<<endl;

        for (int i = 0; i < numCourses; i++) {
            string name;
            double marks, credit;
            cin.ignore();
            cout << "Enter name for Course " << i + 1 << ": ";
            getline(cin, name);
            
            cout << "Enter marks for Course " << i + 1 << ": ";
            cin >> marks;
            
            cout << "Enter credit for Course " << i + 1 << ": ";
            cin >> credit;
        
            addCourse(Course(name, marks, credit));
            cout<<endl;
        }
    }

    
    double CGPAcalculation(double& totalSecuredPoints) const {
        double total_gradepoint = 0, total_creditpoint = 0;
        totalSecuredPoints = 0;

        for (const Course& course : courses) {
            double gradePoint = course.getGradepoint();
            total_gradepoint += gradePoint * course.credit;
            total_creditpoint += course.credit;
            totalSecuredPoints += gradePoint * course.credit;
        }
        
        return total_gradepoint / total_creditpoint;
    }

    
    void displayDetails() const {
        double totalSecuredPoints;
        double cgpa = CGPAcalculation(totalSecuredPoints);

        cout << "\n=== Student Details ===\n";
        cout << "Name: " << name << endl;
        cout << "Roll: " << roll << endl;
        cout<<endl;

        cout << left << setw(40) << "Course" << setw(20) << "Marks" << setw(20) << "Grade" << setw(20) << "GPA" << endl;
        cout << left << setw(38) << "--------" << setw(20) << "--------" << setw(20) << "---------" << setw(20) << "-------" << endl;
        for (const Course& course : courses) {
            cout << left << setw(40) << course.name << setw(20) << course.marks << setw(20)
             << course.getGradeletter() << setw(20) << course.getGradepoint() << endl;
             cout<<endl;
        }

        cout << "Total Secured Points: " <<fixed << setprecision(2)<< totalSecuredPoints << endl;
        cout << "CGPA: " << fixed << setprecision(2) << cgpa << endl;
        cout<<endl;
    }

    
    void saveToFile() const {
        double totalSecuredPoints;
        double cgpa = CGPAcalculation(totalSecuredPoints);

        ofstream file("student_data.txt", ios::app);
        if (!file) {
            cout << "Error! Could not open file for writing.\n";
            return;
        }

        file << "Student Name: " << name << "\nRoll: " << roll << "\n" <<  endl;
        cout<<endl;
        file << "Courses:\n";
        for (const Course& course : courses) {
            file << " - " << course.name << " (Marks: " << course.marks
             << ", Grade: " << course.getGradeletter() 
             <<", GPA:"<<course.getGradepoint() <<")\n";
             cout<<endl;
        }

        file << "\nTotal Secured Points: " << fixed << setprecision(2) << totalSecuredPoints << endl;
        file << "CGPA: " << fixed << setprecision(2) << cgpa << "\n--------------------------\n";
        file.close();

        cout << "Student data successfully saved to file.\n";
    }
};

int main() {
    Student s("", 0);
    s.InputDetails();
    s.displayDetails();
    s.saveToFile();
    system("pause");
    return 0;
}
