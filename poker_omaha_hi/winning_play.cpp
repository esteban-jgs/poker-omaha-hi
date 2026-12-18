#include "winning_play.h"
#include <algorithm>

const int ACE_VALUE = 14;
const int SCORE_BASE = 15; // un valor mayor que cualquier carta

Combination::Combination(Card** cards)
{
	int amountOfEachNumber[ACE_VALUE + 1] = {};
	isSameType = true;

	for (int i = 0; i < SIZE_OF_COMBINATION; i++)
	{
		numbers[i] = cards[i]->getNumber() == 1 ? ACE_VALUE : cards[i]->getNumber();
		amountOfEachNumber[numbers[i]]++;
		isSameType = isSameType && cards[i]->getType() == cards[0]->getType();
	}

	sort(numbers, numbers + SIZE_OF_COMBINATION, [&](int first, int second)
	{
		if (amountOfEachNumber[first] != amountOfEachNumber[second])
		{
			return amountOfEachNumber[first] > amountOfEachNumber[second];
		}
		return first > second;
	});

	for (int i = 0; i < SIZE_OF_COMBINATION; i++)
	{
		repetitions[i] = amountOfEachNumber[numbers[i]];
	}

	bool areAllDifferent = repetitions[0] == 1;
	bool isAceToFive = areAllDifferent && numbers[0] == ACE_VALUE && numbers[1] == 5;
	isConsecutive = areAllDifferent && (numbers[0] - numbers[4] == 4 || isAceToFive);

	if (isAceToFive)
	{
		// En A 2 3 4 5 el as vale 1 y la carta alta es el 5
		for (int i = 0; i < SIZE_OF_COMBINATION; i++)
		{
			numbers[i] = 5 - i;
		}
	}
}

HandResult WinningPlay::getBestPlay(Card** hand, Card** communityCards)
{
	static HighCard highCard;
	static Pair pair;
	static TwoPair twoPair;
	static ThreeOfAKind threeOfAKind;
	static Straight straight;
	static Flush flush;
	static FullHouse fullHouse;
	static FourOfAKind fourOfAKind;
	static StraightFlush straightFlush;
	static RoyalFlush royalFlush;

	// De mayor a menor: la primera que coincide es la jugada
	WinningPlay* plays[] = { &royalFlush, &straightFlush, &fourOfAKind, &fullHouse, &flush,
		&straight, &threeOfAKind, &twoPair, &pair, &highCard };

	HandResult best = { -1, "" };
	Card* cards[SIZE_OF_COMBINATION];

	for (int a = 0; a < SIZE_OF_PLAYER_DECK; a++)
	for (int b = a + 1; b < SIZE_OF_PLAYER_DECK; b++)
	for (int c = 0; c < COMMUNITY_CARD_SIZE; c++)
	for (int d = c + 1; d < COMMUNITY_CARD_SIZE; d++)
	for (int e = d + 1; e < COMMUNITY_CARD_SIZE; e++)
	{
		cards[0] = hand[a];
		cards[1] = hand[b];
		cards[2] = communityCards[c];
		cards[3] = communityCards[d];
		cards[4] = communityCards[e];

		Combination combination(cards);

		for (WinningPlay* play : plays)
		{
			if (!play->isThisPlay(combination))
			{
				continue;
			}

			int score = play->getValue();
			for (int number : combination.numbers)
			{
				score = score * SCORE_BASE + number;
			}

			if (score > best.score)
			{
				best = { score, play->getName() };
			}
			break;
		}
	}

	return best;
}

bool HighCard::isThisPlay(const Combination&)
{
	return true;
}

bool Pair::isThisPlay(const Combination& cards)
{
	return cards.repetitions[0] == 2;
}

bool TwoPair::isThisPlay(const Combination& cards)
{
	return cards.repetitions[0] == 2 && cards.repetitions[2] == 2;
}

bool ThreeOfAKind::isThisPlay(const Combination& cards)
{
	return cards.repetitions[0] == 3;
}

bool Straight::isThisPlay(const Combination& cards)
{
	return cards.isConsecutive;
}

bool Flush::isThisPlay(const Combination& cards)
{
	return cards.isSameType;
}

bool FullHouse::isThisPlay(const Combination& cards)
{
	return cards.repetitions[0] == 3 && cards.repetitions[3] == 2;
}

bool FourOfAKind::isThisPlay(const Combination& cards)
{
	return cards.repetitions[0] == 4;
}

bool StraightFlush::isThisPlay(const Combination& cards)
{
	return cards.isSameType && cards.isConsecutive;
}

bool RoyalFlush::isThisPlay(const Combination& cards)
{
	return cards.isSameType && cards.isConsecutive && cards.numbers[0] == ACE_VALUE;
}
