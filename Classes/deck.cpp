#include"deck.h"

Deck::Deck()
{
	amountCards = 52;
	int position = 0;

	deck = new Card* [amountCards];
	for (int i = 0; i < NUMBER_OF_TYPES; i++)
	{
		for (int j = 0; j < NUMBER_OF_VALUES; j++)
		{
			deck[position] = new Card(ARRAY_OF_VALUES[j], ARRAY_OF_TYPES[i], j + 1, "Images/" + ARRAY_OF_TYPES[i] + "/" + to_string(j + 1) + ".png");
			position++;
		}
	}
}

void Deck::setDeck(Card** newDeck)
{
	deck = newDeck;
}

void Deck::setAmountCards(int newAmountCards)
{
	amountCards = newAmountCards;
}

Card** Deck::getDeck()
{
	return deck;
}

int Deck::getAmountCards()
{
	return amountCards;
}

Deck* Deck::eraseAPosition(int index)
{
	for (int i = index; i < amountCards - 1; i++)
	{
		deck[i] = deck[i + 1];
	}
	amountCards--;

	return this;
}
