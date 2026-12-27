using namespace std;
#include<string>
#include<fstream>
#include<vector>
#include<iostream>
class Student
{
	private:
		inline static int groupnum=1;
		string id;
		string name;
		string level;
		string courses;
		vector<string> SplitLine(string line)
		{
			string separator = "|";
			vector<string>data;
			int ind;
			while ((ind=line.find(separator)) != string::npos)
			{
				data.push_back(line.substr(0, ind));
				line.erase(0, ind + 1);
			}
			data.push_back(line);
			return data;
		}
		Student CopyStdToObj(vector<string>data)
		{
			if (data.size() == 4)
			{
				Student std;
				std.id = data[0];
				std.name = data[1];
				std.level =data[2];
				std.courses = data[3];
				return std;
			}
		}
		vector<Student> ReadFromFile()
		{
			fstream Students("Students.txt", ios::in);
			vector<Student>students;
			if (Students.is_open())
			{
				string line;
				while (getline(Students, line))
				{
					students.push_back(CopyStdToObj(SplitLine(line)));
				}
				return students;
			}
	    }
		vector<string> SplitCourses(string courses)
		{
			int ind;
			vector<string>allcourses;
			courses.erase(0, 9);
			while ((ind = courses.find(',')) != string::npos)
			{
				allcourses.push_back(courses.substr(0, ind));
				courses.erase(0, ind + 1);
			}
			allcourses.push_back(courses);
			return allcourses;
		}
		vector<int> SizeOfGroups(int numberofstudents)
		{
			vector<int>numofstds;
			if (numberofstudents % 5 == 0)
			{
				for (int i = 0;i < numberofstudents / 5;i++)
					numofstds.push_back(5);
			}
			else if (numberofstudents < 5)
				numofstds.push_back(numberofstudents);
			else
			{
				int remaining = 5 + numberofstudents % 5;
				for (int i = 0;i < numberofstudents / 5 - 1;i++)
					numofstds.push_back(5);
				numofstds.push_back(remaining - (remaining / 2));
				numofstds.push_back(remaining / 2);
			}
			return numofstds;
		}
		int IsFound(const vector<string>&ids,string id)
		{
			for (int i = 0;i < ids.size();i++)
			{
				int ind = (ids[i]).find("|");
				string separatedid = ids[i].substr(0, ind-1 );
				/*cout << "[" << separatedid << "]" << endl;
				cout << "[" << id << "]" << endl;*/
				if (id == separatedid)
					return i;
			}
			return -1;
		}
		string GetStudentName(const vector<Student>& students, string studentID)
		{
			for (int i = 0; i < students.size(); i++)
			{
				if (students[i].id == studentID)
					return students[i].name;
			}

			return "";
		}
		void WriteGroupsInFile(vector<string>studentcourses, string coursename, vector<string>&unplaceddata)
		{
		  
			vector<int>groupssize = SizeOfGroups(studentcourses.size());
			fstream groups("groups.txt", ios::app);
			fstream unplaced("Unplaced.txt", ios::app);
			int cycle = 0;
			for(int i=0;i<groupssize.size();i++)
			{
				if (groupssize[i] >= 3)
				{

					groups << "G" << groupnum << " | " << coursename << " | ";
					for (int j = 0;j < groupssize[i];j++)
					{
						if (groups.is_open())
						{
							groups << studentcourses[j + cycle];
						}

					}
					cycle += groupssize[i];
					groupnum++;
					groups << "\n";
				}
				else
				{
					
					vector<Student>students = ReadFromFile();
						for (int j = 0;j < groupssize[i];j++)
						{
							string line;
							int res = IsFound(unplaceddata, studentcourses[j + cycle]);
							if (res == -1)
							{
								
								line = studentcourses[j + cycle] + " | " + GetStudentName(students, studentcourses[j + cycle]) + " | " + coursename;
								unplaceddata.push_back(line);
							}
							else
								unplaceddata[res] +=","+coursename;
							
						}
				}
			}
		}
	public:
		void GroupStudents()
		{
			vector<Student>students = ReadFromFile();
			vector<string>CS101;
			vector<string>MATH201;
			vector<string>ALG204;
			vector<string>SWE301;
			vector<string>PHYS101;
			for (int i = 0;i < students.size();i++)
			{
				vector<string>studentcourses = SplitCourses(students[i].courses);
				for (int j = 0;j < studentcourses.size();j++)
				{
					if (studentcourses[j] == "CS101")
						CS101.push_back(students[i].id);
					else if (studentcourses[j] == "MATH201")
						MATH201.push_back(students[i].id);
					else if (studentcourses[j] == "ALG204")
						ALG204.push_back(students[i].id);
					else if (studentcourses[j] == "SWE301")
						SWE301.push_back(students[i].id);
					else if (studentcourses[j] == "PHYS101")
						PHYS101.push_back(students[i].id);
				}
				
			}
			vector<string>unplaceddata;
			WriteGroupsInFile(CS101, "CS101",unplaceddata);
			WriteGroupsInFile(MATH201, "MATH201",unplaceddata);
			WriteGroupsInFile(ALG204, "ALG204",unplaceddata);
			WriteGroupsInFile(SWE301, "SWE301",unplaceddata);
			WriteGroupsInFile(PHYS101, "PHYS101",unplaceddata);
			fstream unplaced("Unplaced.txt", ios::app);
			if ( unplaced.is_open())
			{
				for (int k = 0;k < unplaceddata.size();k++)
					unplaced << unplaceddata[k] << "\n";
			}

		}
};
int main()
{
	Student s;
	s.GroupStudents();
}