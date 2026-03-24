#include <iostream>
#include <cmath>
using namespace std;

//****************************************************************
//*   FILE NAME: blackjack_game
//*
//*    AUTHOR: Maggie D.
//*
//*   DESCRIPTION: A simple game of blackjack using dice rolls.
//*
//*
//*
//****************************************************************

//****************************************************************
//*   FUNCTION NAME: dealACard
//*
//*   DESCRIPTION: Generates a random number between 1-13, and assigns a card value. 
//*
//*   INPUT: NA
//*
//*   OUTPUT: cardVal (added to player/house total)
//*
//*   EXCEPTIONS THROWN: NA
//****************************************************************

int dealACard() {
    int cardNo;
    int cardVal;
    cardNo = (rand() % 13) + 1;

    switch (cardNo) {
        case 1:
        cardVal = 2;
        break;

        case 2:
        cardVal = 3;
        break;

        case 3:
        cardVal = 4;
        break;
        
        case 4:
        cardVal = 5;
        break;

        case 5:
        cardVal = 6;
        break;

        case 6:
        cardVal = 7;
        break;

        case 7:
        cardVal = 8;
        break;

        case 8:
        cardVal = 9;
        break;

        case 9:
        case 10:
        case 11:
        case 12:
        cardVal = 10;
        break;
        
        case 13:
        cardVal = 11;
        break;

        default:
        cout << "Invalid input." << endl;
        break;
    }

    return cardVal;
}

//****************************************************************
//*   FUNCTION NAME: getWager
//*
//*   DESCRIPTION: Prompts the user to enter an amount of money to wager
//*
//*   INPUT: Money that the player current has [moneyOnHand]
//*
//*   OUTPUT: Amount of money that the player will wager [wagerAmount]
//*
//*   EXCEPTIONS THROWN: Wages that exceed the player's money & wages less than or equal to 0
//****************************************************************

int getWager(int moneyOnHand) { 
    int wagerAmount;

    cout << "Your current balance: $" << moneyOnHand << endl; 
    cout << "Enter amount of money to wager: ";
    cin >> wagerAmount;
    try { 
        if (wagerAmount > moneyOnHand) {
            throw runtime_error("Invalid wager.");
        }
        if (wagerAmount <= 0) {
            throw runtime_error("Wager must be greater than $0.");
        }
        return wagerAmount;
    }

    catch (runtime_error& excpt) {
        cout << "Error: " << excpt.what() << endl;
        wagerAmount = 0;
        return wagerAmount;
    }
}

//****************************************************************
//*   FUNCTION NAME: houseTurn
//*
//*   DESCRIPTION: Deals the house 2 cards, then continues to deal until reaching a certain variable
//*
//*   INPUT: NA
//*
//*   OUTPUT: Total points from the cards the house drew [houseTotal] 
//*
//*   EXCEPTIONS THROWN: NA
//****************************************************************

int houseTurn() { 
    bool houseBust;
    int houseTotal;
    int initialRolls;
    int currentRoll;

    for (initialRolls = 2; initialRolls != 0; initialRolls -=1) { 
        currentRoll = dealACard();
        houseTotal += currentRoll; 
    }

    while (houseBust == false) { // loop continues until the house busts or reaches a total between 17 and 21
        if (houseTotal < 17) {
            currentRoll = dealACard();
            houseTotal += currentRoll;
        }
        if ((houseTotal >= 17) && (houseTotal <= 21)) {
            return houseTotal;
        }
        if (houseTotal > 21) {
            houseBust = true;
            return houseTotal;
        }
    }
    return 0;
}

//****************************************************************
//*   FUNCTION NAME: playerTurn
//*
//*   DESCRIPTION: Deals the player 2 cards, then prompts the player to continue or keep their total.
//*
//*   INPUT: NA
//*
//*   OUTPUT: cardVal (added to player/house total)
//*
//*   EXCEPTIONS THROWN: NA
//****************************************************************

int playerTurn(int playerWager, int playerMoney) {
    bool playerBust;
    int houseTotal;
    int playerTotal;
    int gameOption;
    int currentRoll;
    int initialRolls;

    playerTotal = 0;

    for (initialRolls = 2; initialRolls != 0; initialRolls -=1) {
        currentRoll = dealACard();
        playerTotal += currentRoll; 
    }

    while (playerBust == false) {
        if (playerTotal <= 21) {
            cout << "Your current total is: " << playerTotal << endl;
            cout << "Would you like to (0) hit or (1) stand?" << endl;
            cin >> gameOption;

            if (gameOption == 0) {
                currentRoll = dealACard();
                playerTotal += currentRoll;
            }
            if (gameOption == 1) {
                houseTotal = houseTurn();

                cout << "Player: " << playerTotal << " | House: " << houseTotal << endl; // shows the points for the player and house 

                if (houseTotal > playerTotal) { // house total is greater than player total
                    if (houseTotal > 21) { // house busts and exceeds 21
                        cout << "Player wins!" << endl;
                        playerMoney += playerWager;
                        return playerMoney;
                    }
                    else {
                        cout << "House wins!" << endl; // house doesn't exceed 21
                        playerMoney -= playerWager;
                        return playerMoney;
                    }
                }
                if (houseTotal == playerTotal) { // happens if the player total is equal to the house total
                    cout << "Push. Player neither wins nor loses." << endl;
                    return playerMoney;
                }
                if (houseTotal < playerTotal) { // player's total exceeds house 
                    cout << "Player wins!" << endl;
                    playerMoney += playerWager;
                    return playerMoney;
                }

            }
        }
        if (playerTotal > 21) { // player busts and the house's turn is skipped. subtracts the wage from player's money and returns to main
            playerBust = true;
            cout << "Your current total is: " << playerTotal << endl;
            cout << "You bust! Lose." << endl;
            playerMoney -= playerWager;
            return playerMoney;
        }
    }

    return 0;

}

int main() {
    int money;
    int wagerAmount;
    char playerInput;
    srand(time(NULL)); // random seed generator for dealing cards

    money = 100;
    wagerAmount = 0;

    while (money > 0) {
        while (wagerAmount == 0) {
            wagerAmount = getWager(money);
        }
        money = playerTurn(wagerAmount, money);

        wagerAmount = 0;
        cout << "Money: $" << money << endl;
        cout << "Press any key (q to quit)";
        cin >> playerInput;

        if (playerInput == 'q') {
            cout << "Thank you for playing!" << endl;
            return EXIT_SUCCESS;
        }
    }

    cout << "You have run out of money. Thank you for playing!" << endl;

    return EXIT_SUCCESS;
}