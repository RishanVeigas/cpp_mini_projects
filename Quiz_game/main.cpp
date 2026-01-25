#include<iostream>
#include<string>
#include<fstream>
#define NOQ 6
using namespace std ;
void fetchdata(string questions[],string  options[][4],string  answers[]);
void displayQuiz(string questions[],string  options[][4],string  answers[]);
int main(){
    
    string questions[NOQ],options[NOQ][4],answers[NOQ];
    fetchdata(questions,options,answers);
    displayQuiz(questions,options,answers);
    
    return 0;
}
void fetchdata(string questions[],string  options[][4],string  answers[]){
    string filename="data.txt";
    
    ifstream file(filename);
    if(!file){
        cout<<"File doesn't exist"<<endl;
        return ;
    }
    string line;
    
    for(int i=0;i<NOQ;i++){
        if(!getline(file,questions[i])) break;
        for(int j=0;j<4;j++){
            getline(file,options[i][j]);
        }
        getline(file,answers[i]);
    }
    file.close();
}
void displayQuiz(string questions[],string  options[][4],string  answers[]){
    int score=0;
    int i,j,k;
    char choice;
    cout<<"********* CPP QUIZ GAME **********"<<endl;
    for(i=0;i<NOQ;i++){
           cout<<"Qno.0"<<i+1<<" ";
           cout<<questions[i]<<endl;
           char option='A';
           j=0;
           while(j<4){
                cout<<option<<"."<<options[i][j]<<endl;
                j++;
                option++;
           }
           while(1){
                cout<<"Enter Your choice(A,B,C,D):"<<endl;
                cin>>choice;
                if (!(choice=='A' || choice =='B' || choice=='C' || choice =='D')){
                      cout<<"You can't enter that..try again..!!"<<endl;
                      continue;
                }
                if( choice ==answers[i][0]){
                     score++;
                     cout<<"Your Score:"<<score<<endl;
                     cout<<"Correct answer...!!!"<<endl;
                }
                else{
                    cout<<"Nahh Wrong Answer....."<<endl;
                    int index= answers[i][0]-'A';
                    cout<<"Correct Answer is :"<<options[i][index]<<endl;
                }
                break;
           }
           cout<<"\n";
    }
    cout<<"Finished......."<<endl;
    cout<<"Thanks For Playing the Game..."<<endl;
    cout<<"Your Score(in %):"<< ((float)score/NOQ)*100<<endl;
}