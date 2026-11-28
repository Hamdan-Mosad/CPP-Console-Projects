#include <iostream>
#include<ctime>
#include<cstdlib>
#include<string>
using namespace std;
enum enGameChoice { stone = 1, paper = 2, scissor = 3 };
enum enWinner { Player = 1, Computer = 2, Draw = 3 };
struct stRoundInfo {
    short Roundnumber = 0;
    enGameChoice Player1Choice;
    enGameChoice ComputerChoice;
    enWinner Winner;
    string WinnerName;
};
struct stGameResults{
    short Gameround = 0;
    short PlayerWinTime = 0;
    short ComputerWinTime = 0;
    short DrawTime = 0;
    enWinner GameWinner;
    string NameWinner = "";
};
int randomnumber(int from, int to) {
      return rand() % (to - from + 1) + from;     
}
enGameChoice GetComputerChoice(){
    return (enGameChoice)randomnumber(1, 3);
}
enWinner Whowinarround(stRoundInfo RoundInfo) {
    if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
        return enWinner::Draw;


    switch (RoundInfo.Player1Choice)
    {
    case enGameChoice::paper:
        return(RoundInfo.ComputerChoice == enGameChoice::scissor) ? enWinner::Computer : enWinner::Player;
    case enGameChoice::scissor:
        return(RoundInfo.ComputerChoice == enGameChoice::stone) ? enWinner::Computer : enWinner::Player;
    case enGameChoice::stone:
        return(RoundInfo.ComputerChoice == enGameChoice::paper) ? enWinner::Computer : enWinner::Player;
    }
}
enWinner WhoWontheGame(short Playertime, short Computertime) {
    if (Playertime > Computertime)
        return enWinner::Player;
    else if (Computertime > Playertime)
        return enWinner::Computer;
    else
        return enWinner::Draw;
}
string Choicename(enGameChoice choice) {
    string arraygamechoice[3] = { "Stone", "Paper", "Scissors" };
    return arraygamechoice[choice - 1];
}
string WinnerName(enWinner winner) {
    string arraygamewinner[3] = { "Player1", "Computer", "No Winner (Draw)" };
    return arraygamewinner[winner - 1];
}
enGameChoice ReadPlayer1Choice()
{
    short Choice;
    do
    {
        cout << "\nYour Choice: [1]:Stone, [2]:Paper, [3]:Scissors? ";
        cin >> Choice;
    } while (Choice < 1 || Choice > 3);
    return (enGameChoice)Choice;
}
void PrintRoundResults(stRoundInfo RoundInfo)
{
    cout << "\n____________ Round [" << RoundInfo.Roundnumber << "] ____________\n\n";
    cout << "Player1 Choice: " << Choicename(RoundInfo.Player1Choice) << endl;
    cout << "Computer Choice: " << Choicename(RoundInfo.ComputerChoice) << endl;
    cout << "Round Winner   : [" << RoundInfo.WinnerName << "]\n";
    cout << "_________________________________________\n" << endl;
}
stGameResults PlayGame(short HowManyRounds)
{
    stRoundInfo RoundInfo;
    short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

    for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
    {
        cout << "\nRound [" << GameRound << "] begins:\n";
        RoundInfo.Roundnumber = GameRound;
        RoundInfo.Player1Choice = ReadPlayer1Choice();
        RoundInfo.ComputerChoice = GetComputerChoice();
        RoundInfo.Winner = Whowinarround(RoundInfo);
        RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

        if (RoundInfo.Winner == enWinner::Player)
            Player1WinTimes++;
        else if (RoundInfo.Winner == enWinner::Computer)
            ComputerWinTimes++;
        else
            DrawTimes++;

        PrintRoundResults(RoundInfo);
    }

    return { HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes, WhoWontheGame(Player1WinTimes, ComputerWinTimes),  WinnerName(WhoWontheGame(Player1WinTimes, ComputerWinTimes)) };
}
void StartGame()
{
    char PlayAgain = 'Y';

    do
    {
        system("cls");  
        stGameResults GameResults = PlayGame(3); 
        cout << "\nGame Over! Winner: " << GameResults.NameWinner << endl;

        cout << "\nDo you want to play again? (Y/N): ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
}
int main()
{
    srand((unsigned)time(NULL));
    StartGame();
    return 0;
}