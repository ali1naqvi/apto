/*
 *  ShuffledRoundRobin.h
 *  Apto
 *
 *  Equal-priority scheduler that visits every entry once per sweep in a
 *  freshly randomized order.
 */

#ifndef AptoSchedulerShuffledRoundRobin_h
#define AptoSchedulerShuffledRoundRobin_h

#include "apto/core/Array.h"
#include "apto/core/PriorityScheduler.h"
#include "apto/core/Random.h"
#include "apto/core/SmartPtr.h"

namespace Apto {
  namespace Scheduler {

    class ShuffledRoundRobin : public PriorityScheduler
    {
    private:
      SmartPtr<Random> m_rng;
      Array<bool> m_active;
      Array<int> m_order;
      int m_next;

      void ShuffleOrder();

    public:
      LIB_EXPORT ShuffledRoundRobin(int num_entries, SmartPtr<Random> rng);
      LIB_EXPORT ~ShuffledRoundRobin();

      LIB_EXPORT void AdjustPriority(int entry_id, double priority);
      LIB_EXPORT int Next();

      LIB_EXPORT int EntryLimit() const;
    };

  };
};

#endif
