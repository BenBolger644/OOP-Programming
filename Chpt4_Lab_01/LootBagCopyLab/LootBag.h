#pragma once
class LootBag
{
public:
	static constexpr int MAX_SLOTS{ 5 };
	explicit LootBag(int t_slotCount = 0);
	~LootBag();
	LootBag(LootBag const&) = delete;
	LootBag& operator=(LootBag const&) = delete;
	int slotCount() const;
	int slotValue(int t_index) const;
	bool setSlot(int t_index, int t_value);
	int const* data() const;
private:
	int m_slotCount;
	int* m_slots;

};
