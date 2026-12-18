// Pruebas de las jugadas. No abren ninguna ventana.
#include "../poker_omaha_hi/winning_play.h"
#include <sstream>

int failures = 0;

// "AH XD 7C" son as de corazones, diez de diamantes y siete de treboles
Card** createCards(string text)
{
	Card** cards = new Card * [COMMUNITY_CARD_SIZE];
	istringstream stream(text);
	string code;

	for (int i = 0; stream >> code; i++)
	{
		int number = 1;
		while (ARRAY_OF_VALUES[number - 1] != code[0])
		{
			number++;
		}
		cards[i] = new Card(code[0], string(1, code[1]), number, "");
	}
	return cards;
}

HandResult play(string hand, string table)
{
	return WinningPlay::getBestPlay(createCards(hand), createCards(table));
}

void check(bool condition, string description)
{
	cout << (condition ? "OK    " : "FALLA ") << description << endl;
	failures += condition ? 0 : 1;
}

void checkPlay(string hand, string table, string expected)
{
	string name = play(hand, table).name;
	check(name == expected, hand + " | " + table + " = " + name);
}

int main()
{
	checkPlay("AH KH 2C 3D", "QH JH XH 4S 9C", "ESCALERA REAL");
	checkPlay("9H 8H 2C 3D", "7H 6H 5H AS KC", "ESCALERA DE COLOR");
	checkPlay("9H 9C 2C 3D", "9D 9S 5H AS KC", "POKER");
	checkPlay("9H 9C 2C 3D", "9D KS 5H 6S KC", "FULL HOUSE");
	checkPlay("9H 3H 2C KD", "7H 6H KH AS JC", "COLOR");
	checkPlay("AH 2C 9D 9S", "3H 4D 5S KH KC", "ESCALERA");
	checkPlay("9H 9C 2C 3D", "9D 7S 5H JS KC", "TRIO");
	checkPlay("9H 7C 2C 3D", "9D 7S 5H JS KC", "DOBLE PAR");
	checkPlay("9H 8C 2C 3D", "9D 7S KH JS AC", "PAR");
	checkPlay("9H 8C 2C 3D", "AD 7S KH JS 4C", "CARTA ALTA");

	// Se usan dos cartas de la mano: ni una ni cuatro
	checkPlay("AH 2C 3D 4S", "KH QH 9H 7H 6C", "CARTA ALTA");
	checkPlay("AH AC AD AS", "KH QC 9H 7D 2C", "PAR");

	check(play("AH KC 2D 3S", "AD 9S 7H 8C 4D").score > play("AS QC 2H 3C", "AD 9S 7H 8C 4D").score, "Con el mismo par gana la carta mas alta");
	check(play("6H 2C KD KS", "3H 4D 5S QH QC").score > play("AH 2D 9C 9S", "3H 4D 5S QH QC").score, "La escalera al 6 le gana a la escalera al 5");
	check(play("AH KC 2D 3S", "AD 9S 7H JC QD").score == play("AC KS 2H 3C", "AD 9S 7H JC QD").score, "Dos manos iguales empatan");

	return failures;
}
