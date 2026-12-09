/**
 * @file SourceIDGeoIDMapUtils.cpp
 *
 * This is part of the DUNE DAQ Application Framework, copyright 2020.
 * Licensing/copyright details are in the COPYING file that you should have
 * received with this code.
 */

#include "daqdatafilelibs/SourceIDGeoIDMapUtils.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <set>
#include <utility>
#include <vector>

namespace dunedaq::daqdatafilelibs {

using daqdataformats::SourceID;
using daqdataformats::SourceIDGeoIDMap;
using daqdataformats::SourceIDGeoIDMapEntry;
using detdataformats::GeoID;

namespace {
template<typename Predicate>
std::set<GeoID>
matching_geo_ids(const SourceIDGeoIDMap& geo_id_map, Predicate&& keep)
{
  std::set<GeoID> geo_ids;
  for (size_t idx = 0; idx < geo_id_map.get_num_entries(); ++idx) {
    auto const& entry = geo_id_map.at(idx);
    if (keep(entry)) {
      geo_ids.insert(entry.geo_id);
    }
  }
  return geo_ids;
}
} // namespace ""

SourceIDGeoIDMap
geo_id_map_from_encoded(const encoded_geo_id_map_t& encoded_map)
{
  // std::map iterates in SourceID order, so the entries come out grouped by SourceID
  std::vector<SourceIDGeoIDMapEntry> entries;
  for (auto const& [source_id, encoded_geo_ids] : encoded_map) {
    std::set<uint64_t> seen; // NOLINT(build/unsigned)
    for (auto const& encoded_geo_id : encoded_geo_ids) {
      if (seen.insert(encoded_geo_id).second) {
        entries.emplace_back(source_id, GeoID::decode(encoded_geo_id));
      }
    }
  }
  return SourceIDGeoIDMap(entries);
}

encoded_geo_id_map_t
geo_id_map_to_encoded(const SourceIDGeoIDMap& geo_id_map)
{
  encoded_geo_id_map_t encoded_map;
  for (size_t idx = 0; idx < geo_id_map.get_num_entries(); ++idx) {
    auto const& entry = geo_id_map.at(idx);
    encoded_map[entry.source_id].push_back(entry.geo_id.encode());
  }
  return encoded_map;
}

std::vector<SourceID>
get_source_ids(const SourceIDGeoIDMap& geo_id_map, const GeoID& geo_id)
{
  std::vector<SourceID> source_ids;
  for (size_t idx = 0; idx < geo_id_map.get_num_entries(); ++idx) {
    auto const& entry = geo_id_map.at(idx);
    if (entry.geo_id == geo_id &&
        std::find(source_ids.begin(), source_ids.end(), entry.source_id) == source_ids.end()) {
      source_ids.push_back(entry.source_id);
    }
  }
  return source_ids;
}

std::set<GeoID>
get_shared_geo_ids(const SourceIDGeoIDMap& geo_id_map)
{
  std::set<GeoID> seen;
  return matching_geo_ids(geo_id_map,
                          [&](const SourceIDGeoIDMapEntry& entry) { return !seen.insert(entry.geo_id).second; });
}

std::set<GeoID>
get_all_geo_ids(const SourceIDGeoIDMap& geo_id_map)
{
  return matching_geo_ids(geo_id_map, [](const SourceIDGeoIDMapEntry&) { return true; });
}

std::set<GeoID>
get_geo_ids(const SourceIDGeoIDMap& geo_id_map, detdataformats::DetID::Subdetector subdetector)
{
  return matching_geo_ids(
    geo_id_map, [&](const SourceIDGeoIDMapEntry& entry) { return entry.geo_id.subdetector() == subdetector; });
}

SourceIDGeoIDMap
restricted_to(const SourceIDGeoIDMap& geo_id_map, const RecordIndex& record_index)
{
  std::vector<SourceIDGeoIDMapEntry> entries;
  for (size_t idx = 0; idx < geo_id_map.get_num_entries(); ++idx) {
    auto const& entry = geo_id_map.at(idx);
    if (record_index.contains_fragment(entry.source_id)) {
      entries.push_back(entry);
    }
  }
  return SourceIDGeoIDMap(entries);
}

} // namespace dunedaq::daqdatafilelibs
