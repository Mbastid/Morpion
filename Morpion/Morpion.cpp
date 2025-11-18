#include <iostream>
#include <array>
#include <conio.h>
#include <bitset>
#include <string>


using Board = std::array<char, 9>;
int parties = 0;

unsigned int BitStock;

const char* getPlayer() {
    unsigned int copy = BitStock;
    
    if (copy & 0x01) {
        return "X";
    }
    else {
        return "O";
    }
}

void setPlayer() {
    if (getPlayer() == "X") {
        BitStock <<= 1;
    }
    else {
        BitStock >>= 1;
    }
}


int getGameState() {
    
    return (BitStock & 0x06) >> 1;
}

void setGAmeState() {

    BitStock = BitStock | getGameState() << 1;
}

int GetXwin() {
    return (BitStock & 0x38) >> 3;
}

void SetXwin() {
    BitStock = BitStock | GetXwin() << 3;
}

int GetOwin() {
    return (BitStock & 0x1C0) >> 6;
}

void SetOwin() {
    BitStock = BitStock | GetOwin() << 6;
}

int GetNul() {
    return (BitStock & 0x3E00) >> 9;
}

void SetNul() {
    BitStock = BitStock | GetNul() << 9;
}

int GetGridState() {
    return (BitStock & 0xFC000) >> 14;
}

void SetGridState() {
    BitStock = BitStock | GetGridState() << 14;
}





void afficherPlateau(const Board& b)
{
	system("cls");

    std::cout << "Morpion (Tic-Tac-Toe) en C++\n";
    std::cout << "Disposition des cases :\n";
    std::cout << " 7 | 8 | 9\n";
    std::cout << "---+---+---\n";
    std::cout << " 4 | 5 | 6\n";
    std::cout << "---+---+---\n";
    std::cout << " 1 | 2 | 3\n\n";

    std::cout << "\n";
    std::cout << "Partie : " << (parties+1) << "\n";
    std::cout << "\n";
    std::cout << " " << b[6] << " | " << b[7] << " | " << b[8] << "\n";
    std::cout << "---+---+---\n";
    std::cout << " " << b[3] << " | " << b[4] << " | " << b[5] << "\n";
    std::cout << "---+---+---\n";
    std::cout << " " << b[0] << " | " << b[1] << " | " << b[2] << "\n";
    std::cout << "\n";
}

bool caseLibre(const Board& b, int index)
{
    return b[index] == ' ';
}

bool coupGagnant(const Board& b, char joueur)
{
    const int lignesGagnantes[8][3] = {
        {0, 1, 2}, // lignes
        {3, 4, 5},
        {6, 7, 8},
        {0, 3, 6}, // colonnes
        {1, 4, 7},
        {2, 5, 8},
        {0, 4, 8}, // diagonales
        {2, 4, 6}
    };

    for (const auto& ligne : lignesGagnantes)
	{
        if (b[ligne[0]] == joueur && b[ligne[1]] == joueur && b[ligne[2]] == joueur)
            return true;
    }
    return false;
}

bool plateauPlein(const Board& b)
{
    for (char c : b)
	{
        if (c == ' ')
			return false;
    }
    return true;
}

int demanderCoup(const Board& b, char joueur)
{
    int choix = -1;
    while (true)
	{
        std::cout << "Joueur " << joueur << ", choisissez une case (1-9) : ";
        /*printf("\nBitStock = %u\n", BitStock);*/
        
        if (!(std::cin >> choix))
		{
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Saisie invalide, recommencez.\n";
            continue;
        }

        if (choix < 1 || choix > 9)
		{
            std::cout << "Veuillez entrer un nombre entre 1 et 9.\n";
            continue;
        }

        int index = choix - 1;
        if (caseLibre(b, index)==false)
		{
            std::cout << "Case déjà prise, choisissez-en une autre.\n";
            continue;
        }

        return index;
    }
}

int main()
{
    Board plateau;
    plateau.fill(' ');

    char joueurCourant = 'X';
    bool fini = false;

	while(true)
	{
		while (fini==false)
		{
			afficherPlateau(plateau);

			int index = demanderCoup(plateau, joueurCourant);
			plateau[index] = joueurCourant;

			if (coupGagnant(plateau, joueurCourant))
			{
				afficherPlateau(plateau);
				std::cout << "Le joueur " << joueurCourant << " a gagné !\n";
				fini = true;
			}
			else if (plateauPlein(plateau))
			{
				afficherPlateau(plateau);
				std::cout << "Match nul !\n";
                SetNul();
				fini = true;
			}
			else
			{
				joueurCourant = (joueurCourant == 'X') ? 'O' : 'X';
                setPlayer();
                
			}
		}
		parties++;
		fini = false;
		_getch();
	}
    
    return 0;
}
