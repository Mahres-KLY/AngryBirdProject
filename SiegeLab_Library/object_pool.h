#ifndef SIEGELAB_LIBRARY_OBJECT_POOL_H_
#define SIEGELAB_LIBRARY_OBJECT_POOL_H_

#include <array>
#include <functional>

namespace siege_lab
{

    struct EntityId
    {
        int slot = -1;
        int generation = 0;

        bool operator==(const EntityId& _other) const = default;
    };

    template <typename ValueType, int kCapacity>
    class ObjectPool
    {
    public:
        EntityId Create(ValueType _value)
        {
            for (int slot = 0; slot < kCapacity; ++slot)
            {
                if (!m_is_alive[slot])
                {
                    m_values[slot] = _value;
                    m_is_alive[slot] = true;
                    ++m_live_count;
                    return EntityId{ slot, m_generations[slot] };
                }
            }
            return EntityId{};
        }

        bool IsAlive(EntityId _id) const
        {
            if (_id.slot < 0 || _id.slot >= kCapacity)
            {
                return false;
            }
            return m_is_alive[_id.slot] &&
                m_generations[_id.slot] == _id.generation;
        }

        ValueType* Get(EntityId _id)
        {
            if (!IsAlive(_id))
            {
                return nullptr;
            }
            return &m_values[_id.slot];
        }

        bool Destroy(EntityId _id)
        {
            if (!IsAlive(_id))
            {
                return false;
            }
            FreeSlot(_id.slot);
            return true;
        }

        void Clear()
        {
            for (int slot = 0; slot < kCapacity; ++slot)
            {
                if (m_is_alive[slot])
                {
                    FreeSlot(slot);
                }
            }
        }

        void ForEach(const std::function<void(ValueType&)>& _function)
        {
            for (int slot = 0; slot < kCapacity; ++slot)
            {
                if (m_is_alive[slot])
                {
                    _function(m_values[slot]);
                }
            }
        }

        int GetLiveCount() const
        {
            return m_live_count;
        }

    private:
        void FreeSlot(int _slot)
        {
            m_values[_slot] = ValueType();
            m_is_alive[_slot] = false;
            ++m_generations[_slot];
            --m_live_count;
        }

        std::array<ValueType, kCapacity> m_values{};
        std::array<bool, kCapacity> m_is_alive{};
        std::array<int, kCapacity> m_generations{};
        int m_live_count = 0;
    };

}  

#endif  