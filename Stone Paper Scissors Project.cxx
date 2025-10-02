#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;


int RandomNumber(int From,int To)
{
    int randNum=rand()%(To-From+1)+From;
return randNum;

}


enum enGameChoice{
    Stone=1,Paper=2,Scissors=3
};

enum enWinner{
    Player1=1, Computer=2, Draw=3
};

struct stGameResults
{
    int GameRounds=0;
    short Player1WinTimes=0;
    short Computer2WinTimes=0;
    short DrawTimes=0;
    enWinner GameWinner;
    string WinnerName=" ";
    
};

struct  stRoundInfo
{
    short RoundNumber=0;
   enGameChoice Player1Choice  ;
   enGameChoice ComputerChoice;
   enWinner Winner;
   string WinnerName;
};

enGameChoice ReadPlayer1Choice()
{
    short  Choice=1;
    do
    {
        cout<<"enter choice [1]stone [2]paper [3]scissors"<<endl;
        cin>>Choice;
    }while (Choice<1||Choice>3);
    return (enGameChoice )Choice;
        
}

enGameChoice  GetComputerChoice()
{
    return (enGameChoice )RandomNumber(1,3);
    
}
short ReadHowManyRounds()
{
    short GameRounds=1;
    do{
        cout<<" How many Rounds? "<<endl;
        cin>>GameRounds;
    }while(GameRounds<1 || GameRounds>10);
    return GameRounds;
}
string ChoiceName (enGameChoice Choice)
{
    string arrGameChoice[3]={"Stone","Paper","Scissors"};
    return arrGameChoice[Choice-1];
}
string WinnerName(enWinner Winner)
{
   string arrWinnerName[3]={"Player1","Computer","No Winner"} ;
   return arrWinnerName[Winner-1];
}

enWinner WhoWonTheRound(stRoundInfo RoundInfo)
{
    if(RoundInfo.Player1Choice==RoundInfo.ComputerChoice)
   { 
   return enWinner::Draw;
   }
   switch(RoundInfo.Player1Choice){
   case enGameChoice::Stone:
   if(RoundInfo.ComputerChoice==enGameChoice::Paper)
   return enWinner::Computer;
   break;
   case enGameChoice::Paper:
   if(RoundInfo.ComputerChoice==enGameChoice::Scissors)
   return enWinner::Computer;
   break;
   case enGameChoice::Scissors:
   if(RoundInfo.ComputerChoice==enGameChoice::Stone)
   return enWinner::Computer;
   break;
   }
return enWinner::Player1;
}

void SetWinnerScreenColor(enWinner Winner)
{
    switch(Winner)
    {
        case enWinner::Player1:
        system ("color 2F" );
        break;
         case enWinner::Computer:
        system ("color 4F" );
        break;
         default :
        system ("color 6F" );
        break;
        
    }
}

enWinner WhoWonTheGame(short Player1WinTimes,short Computer2WinTimes)
{
    if(Player1WinTimes>Computer2WinTimes)
    return enWinner::Player1;
    else if (Player1WinTimes<Computer2WinTimes)
    return enWinner::Computer;
    else
     return enWinner::Draw;
}
string Tabs(short NumberOfTabs)
{
    string t=" ";
    for(int i=1;i<NumberOfTabs;i++)
    {
        t=t+"\t";
        cout<<t;
    }
    return t;
}
void ResetScreen()
{
    system("color 0F");
}
void ShowGameOverScreen()
{
    cout<<Tabs(2)<<"----------------------------------"<<endl;
    cout<<Tabs(2)<<"-------+++GameOver+++------"<<endl;
    cout<<Tabs(2)<<"----------------------------------------------"<<endl;
}
stGameResults FillGameResults(int GameRounds,short Player1WinTimes,short Computer2WinTimes,short DrawTimes)
{
    stGameResults GameResults;
    GameResults.GameRounds=GameRounds;
    GameResults.Player1WinTimes=Player1WinTimes;
    GameResults.Computer2WinTimes=Computer2WinTimes;
    GameResults.DrawTimes=DrawTimes;
    GameResults.GameWinner=WhoWonTheGame(Player1WinTimes, Computer2WinTimes);
     GameResults.WinnerName=WinnerName(GameResults.GameWinner);
    
    return GameResults;
}

void ShowFinalGameResults(stGameResults GameResults)
{
    cout<<Tabs(2)<<"Game Rounds "<<GameResults.GameRounds<<endl;
    cout<<Tabs(2)<<"Player won "<<GameResults.Player1WinTimes<<endl;
     cout<<Tabs(2)<<"computer won "<<GameResults.Computer2WinTimes<<endl;
     cout<<Tabs(2)<<"Draw times "<<GameResults.DrawTimes<<endl;
    
     cout<<Tabs(2)<<"winner name  "<<GameResults.WinnerName<<endl;
     SetWinnerScreenColor(GameResults.GameWinner);
    
}



void PrintRoundResults(stRoundInfo RoundInfo)
{
    cout<<"-----------------------Round[  "<<RoundInfo.RoundNumber<<" ] ----------"<<endl;
    cout<<"player choice : "<<ChoiceName(RoundInfo.Player1Choice)<<endl;
     cout<<"computer choice : "<<ChoiceName(RoundInfo.ComputerChoice)<<endl;
     cout<<"Winner : "<<"Round winner [ "<<RoundInfo.WinnerName<<"]"<<endl;
     cout<<"\n-----------------------------------------\n";
     
     SetWinnerScreenColor(RoundInfo.Winner);
    
}
stGameResults PlayGame(short HowManyRounds)
{
    stRoundInfo RoundInfo;
    short Player1WinTimes=0;
    short Computer2WinTimes=0;
    short DrawTimes=0;
    for(short GameRound=1;GameRound<=HowManyRounds;GameRound++)
    {
        cout<<"Round [ "<<GameRound<<" ] begins ";
        RoundInfo.RoundNumber=GameRound;
        RoundInfo.Player1Choice=ReadPlayer1Choice();
         RoundInfo.ComputerChoice=GetComputerChoice();
         RoundInfo.Winner=WhoWonTheRound(RoundInfo);
        RoundInfo.WinnerName=WinnerName(RoundInfo.Winner);
        
    
    if(RoundInfo.Winner==enWinner::Player1)
    Player1WinTimes++;
    else if(RoundInfo.Winner==enWinner::Computer)
    Computer2WinTimes++;
    else 
    DrawTimes++;
    PrintRoundResults(RoundInfo);
    }
    return FillGameResults(HowManyRounds,Player1WinTimes,Computer2WinTimes,DrawTimes);
    
}
void StartGame()
{
    char PlayAgain='Y';
    do
    {
        ResetScreen ();
        stGameResults  GameResults=PlayGame (ReadHowManyRounds());
         ShowGameOverScreen ();
        ShowFinalGameResults (GameResults);
       cout<<endl ;
       cout<<Tabs (3)<<"Do you play again?";
        cin>>PlayAgain;
    }while (PlayAgain=='Y' || PlayAgain=='y');
    
    }
    
    int main ()
    {	srand ((unsigned)time (NULL));
        StartGame ();
        return 0;
    }
