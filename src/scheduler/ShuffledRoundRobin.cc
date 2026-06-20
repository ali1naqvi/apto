/*
 *  ShuffledRoundRobin.cc
 *  Apto
 */

#include "apto/scheduler/ShuffledRoundRobin.h"


Apto::Scheduler::ShuffledRoundRobin::ShuffledRoundRobin(int num_entries, SmartPtr<Random> rng)
  : m_rng(rng)
  , m_active(num_entries)
  , m_order(num_entries)
  , m_next(num_entries)
{
  m_active.SetAll(false);
  for (int i = 0; i < num_entries; i++) m_order[i] = i;
}


Apto::Scheduler::ShuffledRoundRobin::~ShuffledRoundRobin() { ; }


void Apto::Scheduler::ShuffledRoundRobin::AdjustPriority(int entry_id, double priority)
{
  m_active[entry_id] = (priority != 0.0);
}


void Apto::Scheduler::ShuffledRoundRobin::ShuffleOrder()
{
  for (int i = 0; i < m_order.GetSize(); i++) m_order[i] = i;

  // Fisher-Yates gives each permutation equal probability while consuming a
  // deterministic sequence of RNG draws for a fixed seed.
  for (int i = m_order.GetSize() - 1; i > 0; i--) {
    const int j = static_cast<int>(m_rng->GetUInt(i + 1));
    const int tmp = m_order[i];
    m_order[i] = m_order[j];
    m_order[j] = tmp;
  }
  m_next = 0;
}


int Apto::Scheduler::ShuffledRoundRobin::Next()
{
  const int entry_count = m_order.GetSize();

  while (true) {
    if (m_next == entry_count) ShuffleOrder();

    const int entry_id = m_order[m_next++];
    if (m_active[entry_id]) return entry_id;
  }
}


int Apto::Scheduler::ShuffledRoundRobin::EntryLimit() const
{
  return m_active.GetSize();
}
