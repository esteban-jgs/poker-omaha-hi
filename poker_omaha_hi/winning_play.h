#pragma once
#include "../Classes/player_hand.h"

using namespace std;

const int SIZE_OF_COMBINATION = 5;

// Cinco cartas ordenadas por repeticiones y luego por valor: 7 7 7 K K, o A Q 9 4 2
struct Combination
{
	int numbers[SIZE_OF_COMBINATION];
	int repetitions[SIZE_OF_COMBINATION];
	bool isSameType;
	bool isConsecutive;

	Combination(Card** cards);
};

// Resultado de una mano: mientras mayor el puntaje, mejor es. Incluye el desempate.
struct HandResult
{
	int score;
	string name;
};

class WinningPlay
{
private:
	int value;
	string name;

public:
	WinningPlay(int aValue, string aName) : value(aValue), name(aName) {}
	virtual ~WinningPlay() {}

	int getValue() { return value; }
	string getName() { return name; }

	virtual bool isThisPlay(const Combination& cards) = 0;

	// En Omaha se usan exactamente dos cartas de la mano y tres de la mesa
	static HandResult getBestPlay(Card** hand, Card** communityCards);
};

class HighCard : public WinningPlay
{
public:
	HighCard() : WinningPlay(0, "CARTA ALTA") {}
	bool isThisPlay(const Combination& cards) override;
};

class Pair : public WinningPlay
{
public:
	Pair() : WinningPlay(1, "PAR") {}
	bool isThisPlay(const Combination& cards) override;
};

class TwoPair : public WinningPlay
{
public:
	TwoPair() : WinningPlay(2, "DOBLE PAR") {}
	bool isThisPlay(const Combination& cards) override;
};

class ThreeOfAKind : public WinningPlay
{
public:
	ThreeOfAKind() : WinningPlay(3, "TRIO") {}
	bool isThisPlay(const Combination& cards) override;
};

class Straight : public WinningPlay
{
public:
	Straight() : WinningPlay(4, "ESCALERA") {}
	bool isThisPlay(const Combination& cards) override;
};

class Flush : public WinningPlay
{
public:
	Flush() : WinningPlay(5, "COLOR") {}
	bool isThisPlay(const Combination& cards) override;
};

class FullHouse : public WinningPlay
{
public:
	FullHouse() : WinningPlay(6, "FULL HOUSE") {}
	bool isThisPlay(const Combination& cards) override;
};

class FourOfAKind : public WinningPlay
{
public:
	FourOfAKind() : WinningPlay(7, "POKER") {}
	bool isThisPlay(const Combination& cards) override;
};

class StraightFlush : public WinningPlay
{
public:
	StraightFlush() : WinningPlay(8, "ESCALERA DE COLOR") {}
	bool isThisPlay(const Combination& cards) override;
};

class RoyalFlush : public WinningPlay
{
public:
	RoyalFlush() : WinningPlay(9, "ESCALERA REAL") {}
	bool isThisPlay(const Combination& cards) override;
};
