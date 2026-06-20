/*
 *  ShuffledRoundRobin.h
 *  Apto
 *
 *  Redistribution and use in source and binary forms, with or without modification, are permitted provided that the
 *  following conditions are met:
 *
 *  1.  Redistributions of source code must retain the above copyright notice, this list of conditions and the
 *      following disclaimer.
 *  2.  Redistributions in binary form must reproduce the above copyright notice, this list of conditions and the
 *      following disclaimer in the documentation and/or other materials provided with the distribution.
 *  3.  Neither the name of David Michael Bryson, nor the names of contributors may be used to endorse or promote
 *      products derived from this software without specific prior written permission.
 *
 *  THIS SOFTWARE IS PROVIDED BY DAVID MICHAEL BRYSON AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES,
 *  INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 *  DISCLAIMED. IN NO EVENT SHALL DAVID MICHAEL BRYSON OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 *  SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 *  SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 *  WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE
 *  USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 */

#ifndef AptoSchedulerShuffledRoundRobin_h
#define AptoSchedulerShuffledRoundRobin_h

#include "apto/core/Array.h"
#include "apto/core/PriorityScheduler.h"
#include "apto/core/Random.h"
#include "apto/core/SmartPtr.h"


namespace Apto {
  namespace Scheduler {
    
    // ShuffledRoundRobin - priority agnostic round robin scheduler
    // --------------------------------------------------------------------------------------------------------------
    //  Like RoundRobin, every active entry is executed exactly once per sweep, so all entries receive an equal
    //  number of CPU cycles. Unlike RoundRobin, the visitation order within each sweep is reshuffled uniformly at
    //  random, which removes the fixed cell-id ordering bias that can advantage a consistent set of positions in
    //  within-cycle interactions (sensing, attacking, movement into a contested cell, etc).
    
    class ShuffledRoundRobin : public PriorityScheduler
    {
    private:
      Array<bool> m_active;
      Array<int> m_sweep;       // shuffled order of active entry ids for the current sweep
      int m_sweep_index;        // index of the next entry to hand out from m_sweep
      SmartPtr<Random> m_rng;
      
      void buildSweep();
      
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
