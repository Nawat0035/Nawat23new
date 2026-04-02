#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<cstdlib>

using namespace std;

char score2grade(int score){
    if(score >= 80) return 'A';
    if(score >= 70) return 'B';
    if(score >= 60) return 'C';
    if(score >= 50) return 'D';
    else return 'F';
}

string toUpperStr(string x){
    string y = x;
    for(unsigned i = 0; i < x.size();i++) y[i] = toupper(x[i]);
    return y;
}

void importDataFromFile(string filename, vector<string> &names, vector<int> &scores, vector<char> &grades) {
    
    ifstream filen(filename.c_str());
    string line;
    
    while (getline(filen, line)){
        string name = "";
        int i=0;
        while (line[i] != ':'){
            name += line[i];
            i++;
        }
        
        string score_part = line.substr(i+1);
        int s1, s2, s3;
        sscanf(score_part.c_str(), "%d %d %d", &s1, &s2, &s3);
        int sum = s1+s2+s3;
        
        names.push_back(name);
        scores.push_back(sum);
        grades.push_back(score2grade(sum));
    }
    filen.close();
}

void getCommand(string &command, string &key) {
    
    string s;
    cout << "Please input your command: \n";
    getline(cin, s);
    
    int space=-1;
    int n=s.size();
    for(int i=0; i<n; i++){
        if(s[i] == ' '){
            space = i;
            break;
        }
    }

    if (space == -1) {
        command = s;
        key = "";
    }else{
        command = s.substr(0, space);
        key = s.substr(space+1);
    }
}

void searchName(vector<string> names, vector<int> scores, vector<char> grades, string key) {
    int n = names.size();
    bool found = false;
    
    cout << "---------------------------------\n";
    
    for (int i=0; i< n; i++){
        string namecurrent = names[i];
        if (toUpperStr(namecurrent) == key) {
            cout << namecurrent << "'s score = " << scores[i] << endl;
            cout << namecurrent << "'s grade = " << grades[i] << endl;
            found = true;
            break;
        }
    }

    if (found == false) {
        cout << "Cannot found.\n";
    }

    cout << "---------------------------------\n";
}

void searchGrade(vector<string> names, vector<int> scores, vector<char> grades, string key) {
    int n = names.size();
    bool found = false;
    char targetgrade = key[0];

    cout << "---------------------------------\n";

    for (int i=0; i<n; i++){
        char gradecurrent = grades[i];
        if (gradecurrent == targetgrade){
            cout << names[i] << " (" << scores[i] << ")\n";
            found = true;
        }
    }

    if (found == false) {
        cout << "Cannot found.\n";
    }

    cout << "---------------------------------\n";
}


int main(){
    string filename = "name_score.txt";
    vector<string> names;
    vector<int> scores;
    vector<char> grades; 
    importDataFromFile(filename, names, scores, grades);
    
    do{
        string command, key;
        getCommand(command,key);
        command = toUpperStr(command);
        key = toUpperStr(key);
        if(command == "EXIT") break;
        else if(command == "GRADE") searchGrade(names, scores, grades, key);
        else if(command == "NAME") searchName(names, scores, grades, key);
        else{
            cout << "---------------------------------\n";
            cout << "Invalid command.\n";
            cout << "---------------------------------\n";
        }
    }while(true);
    
    return 0;
}
