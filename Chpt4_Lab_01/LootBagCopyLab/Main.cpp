#include "LootBag.h"
#include <iostream>

int previewFirst(LootBag t_bag)
{
	t_bag.setSlot(0, 99);
	return t_bag.slotValue(0);
}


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

	{
		std::cout << "Chained assignment\n";
		LootBag a{ 1 };
		LootBag b{ 2 };
		LootBag c{ 3 };
		c.setSlot(0, 88);
		a = b = c;
		std::cout << "A first: " << a.slotValue(0) << '\n';
		std::cout << "B first: " << b.slotValue(0) << '\n';
		std::cout << "C first: " << c.slotValue(0) << '\n';
		bool allIndependent = (a.data() != b.data()) && (b.data() != c.data()) && (a.data() != c.data());
		std::cout << "All independent: " << allIndependent << '\n';
	}

	{
		std::cout << "By-value preview\n";
		LootBag original{ 1 };
		original.setSlot(0, 7);
		int preview = previewFirst(original);
		std::cout << "Preview: " << preview << '\n';
		std::cout << "Original: " << original.slotValue(0) << '\n';
	}

	{
		std::cout << "Empty bag\n";
		LootBag empty{ 0 };
		std::cout << "Count: " << empty.slotCount() << '\n';
		std::cout << "No allocation: " << (empty.data() == nullptr) << '\n';
	}

	return 0;
}