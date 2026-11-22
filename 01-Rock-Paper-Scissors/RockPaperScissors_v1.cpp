#include <iostream>
#include<string>
#include<cstdlib>
#include<ctime>
using namespace std;
enum enchoice{stone=1,paper=2,scissor=3};
enum enWinner { Player = 1, Computer = 2, Draw = 3 };
int randomnumber(int from, int to) {
    int randomnumber = rand() % (to - from + 1) + from;
    return randomnumber;
}
int Howmanygamesplay() {
    int number = 0;
    do {
        cout << "How many round go to play?\n";
        cin >> number;
    } while (number <= 0);
    return number;
}
int choicecantplay() {
    int number = 0;

    do {
        cout << "choice your pling?\n";
        cout << "----------------------------------\n";
        cout << "the choice\n [1]:stone\n[2]:paper\n[3]:scissor\n";
        cout << "-----------------------------------------------------\n";
        cin >> number;
    } while (number < 1 || number > 3);
    return number;
}
enchoice ReadPlayerChoice() {
    int choice = choicecantplay(); 

    switch (choice) {
    case 1:
        return enchoice::stone;
    case 2:
        return enchoice::paper;
    case 3:
        return enchoice::scissor;
    default:
        return enchoice::stone; 
    }
}
enchoice ReadComputerChoice() {
    int choice = randomnumber(1,3);

    switch (choice) {
    case 1:
        return enchoice::stone;
    case 2:
        return enchoice::paper;
    case 3:
        return enchoice::scissor;
    default:
        return enchoice::stone;
    }
}

enWinner WhoWonTheRound(enchoice playerChoice, enchoice computerChoice) {
    if (playerChoice == computerChoice) {
        return enWinner::Draw;
    }

    switch (playerChoice) {
    case enchoice::stone:
        if (computerChoice == enchoice::paper) return enWinner::Computer;
        break;
    case enchoice::paper:
        if (computerChoice == enchoice::scissor) return enWinner::Computer;
        break;
    case enchoice::scissor:
        if (computerChoice == enchoice::stone) return enWinner::Computer;
        break;
    }
    return enWinner::Player;
}
string ChoiceName(enchoice choice) {
    string arrChoices[3] = { "Stone", "Paper", "Scissor" };
    return arrChoices[choice - 1];
}
void SetWinnerScreenColor(enWinner winner) {
    switch (winner) {
    case enWinner::Player:
        system("color 2F"); 
        break;

    case enWinner::Computer:
        system("color 4F");
        cout << "\a";
        break;

    default:
        system("color 6F");
        break;
    }
}
void PlayGame() {
    int totalRounds = Howmanygamesplay();
    int playerWins = 0, computerWins = 0, drawTimes = 0;

    for (int currentRound = 1; currentRound <= totalRounds; currentRound++) {
        cout << "\n================ Round [" << currentRound << " of " << totalRounds << "] ================\n";
        cout << "Remaining Rounds: " << (totalRounds - currentRound) << "\n";

        enchoice playerChoice = ReadPlayerChoice();
        enchoice computerChoice = ReadComputerChoice();
        enWinner roundWinner = WhoWonTheRound(playerChoice, computerChoice);

        if (roundWinner == enWinner::Player)
            playerWins++;
        else if (roundWinner == enWinner::Computer)
            computerWins++;
        else
            drawTimes++;

        SetWinnerScreenColor(roundWinner);

        cout << "\n--- Round [" << currentRound << "] Results ---\n";
        cout << "Player Choice  : " << ChoiceName(playerChoice) << "\n";
        cout << "Computer Choice: " << ChoiceName(computerChoice) << "\n";
        cout << "Round Winner   : ";
        if (roundWinner == enWinner::Player) cout << "[Player]\n";
        else if (roundWinner == enWinner::Computer) cout << "[Computer]\n";
        else cout << "[No Winner - Draw]\n";

        cout << "Current Score  : Player [" << playerWins << "] - Computer [" << computerWins << "] - Draws [" << drawTimes << "]\n";
        cout << "------------------------------------------\n";
    }

    cout << "\n==========================================\n";
    cout << "               GAME OVER                  \n";
    cout << "==========================================\n";
    cout << "Total Rounds Played: " << totalRounds << "\n";
    cout << "Player Final Score : " << playerWins << "\n";
    cout << "Computer Final Score: " << computerWins << "\n";
    cout << "Draw Times         : " << drawTimes << "\n";
    cout << "Final Winner       : ";
    if (playerWins > computerWins) cout << "Player Wins the Game!\n";
    else if (computerWins > playerWins) cout << "Computer Wins the Game!\n";
    else cout << "It's a Draw Game!\n";
    cout << "==========================================\n";
}
void StartGame() {
    char playAgain = 'y';

    do {
        system("cls"); 
        PlayGame();  

        cout << "\nDo you want to play again? [Y/N]: ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');
}
int main()
{
    srand((unsigned)time(NULL));
    
    StartGame();
    return 0;
}
