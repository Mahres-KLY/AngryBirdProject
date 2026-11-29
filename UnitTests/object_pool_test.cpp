#include "pch.h"

#include "object_pool.h"

namespace siege_lab
{

TEST(Pool, CapacityLimit)
{
  ObjectPool<int, 3> pool;

  EntityId id_a = pool.Create(10);
  EntityId id_b = pool.Create(20);
  EntityId id_c = pool.Create(30);
  EntityId id_d = pool.Create(40);

  EXPECT_TRUE(pool.IsAlive(id_a));
  EXPECT_TRUE(pool.IsAlive(id_b));
  EXPECT_TRUE(pool.IsAlive(id_c));
  EXPECT_FALSE(pool.IsAlive(id_d));
  EXPECT_EQ(10, *pool.Get(id_a));
  EXPECT_EQ(20, *pool.Get(id_b));
  EXPECT_EQ(30, *pool.Get(id_c));
  EXPECT_EQ(3, pool.GetLiveCount());
}

TEST(Pool, RecycledSlotChangesGeneration)
{
  ObjectPool<int, 1> pool;

  EntityId id_a = pool.Create(7);
  pool.Destroy(id_a);
  EntityId id_b = pool.Create(42);

  EXPECT_EQ(0, id_b.slot);
  EXPECT_EQ(id_a.slot, id_b.slot);
  EXPECT_NE(id_a.generation, id_b.generation);
}

TEST(Pool, StaleHandleRejected)
{
  ObjectPool<int, 1> pool;

  EntityId id_a = pool.Create(7);
  pool.Destroy(id_a);
  EntityId id_b = pool.Create(42);

  EXPECT_EQ(nullptr, pool.Get(id_a));
  ASSERT_NE(nullptr, pool.Get(id_b));
  EXPECT_EQ(42, *pool.Get(id_b));
}

TEST(Pool, LiveAddressStable)
{
  ObjectPool<int, 3> pool;

  EntityId id_a = pool.Create(10);
  int* address_a = pool.Get(id_a);
  pool.Create(20);
  pool.Create(30);

  EXPECT_EQ(address_a, pool.Get(id_a));
  EXPECT_EQ(10, *pool.Get(id_a));
}

TEST(Pool, ClearInvalidatesHandles)
{
  ObjectPool<int, 2> pool;

  EntityId id_a = pool.Create(10);
  EntityId id_b = pool.Create(20);
  pool.Clear();

  EXPECT_EQ(nullptr, pool.Get(id_a));
  EXPECT_EQ(nullptr, pool.Get(id_b));
  EXPECT_EQ(0, pool.GetLiveCount());

  EntityId id_c = pool.Create(30);
  ASSERT_NE(nullptr, pool.Get(id_c));
  EXPECT_EQ(30, *pool.Get(id_c));
}

}  // namespace siege_lab
