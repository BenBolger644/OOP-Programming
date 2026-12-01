#include "LootBag.h"
#include <cassert>

LootBag::LootBag(int t_slotCount)
	: m_slotCount{ (t_slotCount >= 0 && t_slotCount <= MAX_SLOTS) ? t_slotCount : 0 }
	, m_slots{ nullptr }
{
	if (m_slotCount > 0)
	{
		m_slots = new int[m_slotCount]{};
		for (int i = 0; i < m_slotCount; ++i)
		{
			m_slots[i] = 10 * (i + 1);
		}
	}
}

LootBag::~LootBag()
{
	delete[] m_slots;
}

int LootBag::slotCount() const
{
	return m_slotCount;
}

int LootBag::slotValue(int t_index) const
{
	assert(t_index >= 0 && t_index < m_slotCount);
	return m_slots[t_index];
}

bool LootBag::setSlot(int t_index, int t_value)
{
	if (t_index < 0 || t_index >= m_slotCount)
	{
		return false;
	}
	m_slots[t_index] = t_value;
	return true;
}

int const* LootBag::data() const
{
	return m_slots;
}