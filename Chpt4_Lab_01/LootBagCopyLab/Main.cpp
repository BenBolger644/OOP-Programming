#include "LootBag.h"
#include <iostream>

int main()
{
	std::cout << std::boolalpha;
	std::cout << "Loot bag copy lab\n";

	{
		std::cout << "Basic Bag\n";
		LootBag bag{ 3 };
		std::cout << "Count: " << bag.slotCount() << '\n';
		std::cout << "First: " << bag.slotValue(0) << '\n';
		std::cout << "Last: " << bag.slotValue(bag.slotCount() - 1) << '\n';
		bool changed = bag.setSlot(1, 45);
		std::cout << "Middle changed: " << changed << '\n';
		std::cout << "Middle: " << bag.slotValue(1) << '\n';
	}

	{
		std::cout << "Deep assignment\n";
		LootBag source{ 3 };
		source.setSlot(0, 77);
		LootBag target{ 1 };
		target = source;
		target.setSlot(0, 9);
		std::cout << "Source: " << source.slotValue(0) << '\n';
		std::cout << "Target: " << target.slotValue(0) << '\n';
		std::cout << "Independent storage: " << (source.data() != target.data()) << '\n';

		LootBag* alias{ &target };
		target = *alias;
		std::cout << "Self Assignment\n";
		std::cout << "Target still: " << target.slotValue(0) << '\n';
	}

	{
		std::cout << "Copy constructor\n";
		LootBag source{ 2 };
		LootBag copied = source;
		copied.setSlot(1, 5);
		std::cout << "Source middle: " << source.slotValue(1) << '\n';
		std::cout << "Copy middle: " << copied.slotValue(1) << '\n';
		std::cout << "Independent storage: " << (source.data() != copied.data()) << '\n';
	}

	return 0;
}