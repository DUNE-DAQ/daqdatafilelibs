/**
 * @file RecordIndex.cpp
 *
 * This is part of the DUNE DAQ Application Framework, copyright 2020.
 * Licensing/copyright details are in the COPYING file that you should have
 * received with this code.
 */

#include "daqdatafilelibs/RecordIndex.hpp"

#include <optional>
#include <set>

namespace dunedaq::daqdatafilelibs {

bool
SourceIDSelector::matches(const daqdataformats::SourceID& source_id, const FragmentInfo& info) const
{
  return (!subsystem || source_id.subsystem == *subsystem) &&
         (!fragment_type || info.fragment_type == *fragment_type) && (!subdetector || info.subdetector == *subdetector);
}

std::optional<FragmentInfo>
RecordIndex::get_fragment_info(const SourceID& source_id) const
{
  auto iter = m_fragments.find(source_id);
  if (iter == m_fragments.end()) {
    return std::nullopt;
  }
  return iter->second;
}

std::set<daqdataformats::SourceID>
RecordIndex::get_fragment_source_ids(const SourceIDSelector& selector) const
{
  std::set<SourceID> source_ids;
  for (auto const& [source_id, info] : m_fragments) {
    if (selector.matches(source_id, info)) {
      source_ids.insert(source_id);
    }
  }
  return source_ids;
}

} // namespace dunedaq::daqdatafilelibs
