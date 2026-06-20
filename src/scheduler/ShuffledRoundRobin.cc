/*
 *  ShuffledRoundRobin.cc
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

#include "apto/scheduler/ShuffledRoundRobin.h"


Apto::Scheduler::ShuffledRoundRobin::ShuffledRoundRobin(int num_entries, SmartPtr<Random> rng)
  : m_active(num_entries), m_sweep(0), m_sweep_index(0), m_rng(rng)
{
  m_active.SetAll(false);
}

Apto::Scheduler::ShuffledRoundRobin::~ShuffledRoundRobin() { ; }


void Apto::Scheduler::ShuffledRoundRobin::AdjustPriority(int entry_id, double priority)
{
  // Priority-agnostic: a non-zero priority simply marks the entry as eligible to run.
  if (priority == 0.0) m_active[entry_id] = false;
  else m_active[entry_id] = true;
}


void Apto::Scheduler::ShuffledRoundRobin::buildSweep()
{
  // Snapshot the currently-active entries.
  int num_active = 0;
  for (int i = 0; i < m_active.GetSize(); i++) if (m_active[i]) num_active++;

  m_sweep.Resize(num_active);
  int idx = 0;
  for (int i = 0; i < m_active.GetSize(); i++) if (m_active[i]) m_sweep[idx++] = i;

  // Fisher-Yates shuffle so the sweep order is a uniformly random permutation while
  // each active entry still appears exactly once (preserving equal cycle allocation).
  for (int i = num_active - 1; i > 0; i--) {
    const int j = m_rng->GetInt(i + 1);
    const int tmp = m_sweep[i];
    m_sweep[i] = m_sweep[j];
    m_sweep[j] = tmp;
  }

  m_sweep_index = 0;
}


int Apto::Scheduler::ShuffledRoundRobin::Next()
{
  // Hand out the next entry in the current shuffled sweep, rebuilding (reshuffling)
  // whenever the sweep is exhausted. Entries that became inactive mid-sweep are
  // skipped so a dead entry is never scheduled.
  if (m_sweep_index >= m_sweep.GetSize()) buildSweep();

  while (m_sweep_index < m_sweep.GetSize()) {
    const int entry_id = m_sweep[m_sweep_index++];
    if (m_active[entry_id]) return entry_id;
    if (m_sweep_index >= m_sweep.GetSize()) buildSweep();
  }

  // No active entries remain.
  return -1;
}


int Apto::Scheduler::ShuffledRoundRobin::EntryLimit() const
{
  return m_active.GetSize();
}
