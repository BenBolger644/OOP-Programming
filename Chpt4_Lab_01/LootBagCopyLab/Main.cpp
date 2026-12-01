#include "LootBag.h"
#include <iostream>

int main()
{
	std::cout << std::boolalpha;
	std::cout << "Loot bag copy lab\n";

	std::cout << "Basic Bag\n";
	LootBag bag{ 3 };
	std::cout << "Count: " << bag.slotCount() << '\n';
	std::cout << "First: " << bag.slotValue(0) << '\n';
	std::cout << "Last: " << bag.slotValue(bag.slotCount() - 1) << '\n';
	bool changed = bag.setSlot(1, 45);
	std::cout << "Middle changed: " << changed << '\n';
	std::cout << "Middle: " << bag.slotValue(1) << '\n';
	return 0;
}