/**
 * @file SourceIDGeoIDMapUtils.hpp Queries on a SourceIDGeoIDMap that readers of raw data files need
 *
 * This is part of the DUNE DAQ Application Framework, copyright 2020.
 * Licensing/copyright details are in the COPYING file that you should have
 * received with this code.
 */

#ifndef DAQDATAFILELIBS_INCLUDE_DAQDATAFILELIBS_SOURCEIDGEOIDMAPUTILS_HPP_
#define DAQDATAFILELIBS_INCLUDE_DAQDATAFILELIBS_SOURCEIDGEOIDMAPUTILS_HPP_

#include "daqdatafilelibs/RecordIndex.hpp"

#include "daqdataformats/SourceID.hpp"
#include "daqdataformats/SourceIDGeoIDMap.hpp"

#include "detdataformats/DetID.hpp"
#include "detdataformats/GeoID.hpp"

#include <cstdint>
#include <map>
#include <set>
#include <vector>

namespace dunedaq::daqdatafilelibs {

/// The map with packed 64-bit GeoIDs, as raw data files store it
using encoded_geo_id_map_t = std::map<daqdataformats::SourceID, std::vector<uint64_t>>; // NOLINT(build/unsigned)

/// Reads a stored map. Every stored pair is kept, even a GeoID listed under more than one SourceID.
daqdataformats::SourceIDGeoIDMap
geo_id_map_from_encoded(const encoded_geo_id_map_t& encoded_map);

encoded_geo_id_map_t
geo_id_map_to_encoded(const daqdataformats::SourceIDGeoIDMap& geo_id_map);

/// Every SourceID that a GeoID is listed under (more than one only in a stored map that breaks the rule)
std::vector<daqdataformats::SourceID>
get_source_ids(const daqdataformats::SourceIDGeoIDMap& geo_id_map, const detdataformats::GeoID& geo_id);

/// The GeoIDs listed under more than one SourceID
std::set<detdataformats::GeoID>
get_shared_geo_ids(const daqdataformats::SourceIDGeoIDMap& geo_id_map);

std::set<detdataformats::GeoID>
get_all_geo_ids(const daqdataformats::SourceIDGeoIDMap& geo_id_map);

std::set<detdataformats::GeoID>
get_geo_ids(const daqdataformats::SourceIDGeoIDMap& geo_id_map, detdataformats::DetID::Subdetector subdetector);

/// The part of the map covering only the fragments present in a record, so that per-record
/// answers never report GeoIDs whose fragment is missing
daqdataformats::SourceIDGeoIDMap
restricted_to(const daqdataformats::SourceIDGeoIDMap& geo_id_map, const RecordIndex& record_index);

} // namespace dunedaq::daqdatafilelibs

#endif // DAQDATAFILELIBS_INCLUDE_DAQDATAFILELIBS_SOURCEIDGEOIDMAPUTILS_HPP_
