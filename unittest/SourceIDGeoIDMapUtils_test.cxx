/**
 * @file SourceIDGeoIDMapUtils_test.cxx Unit tests of the SourceIDGeoIDMap queries for file readers
 *
 * This is part of the DUNE DAQ Application Framework, copyright 2020.
 * Licensing/copyright details are in the COPYING file that you should have
 * received with this code.
 */

#include "daqdatafilelibs/SourceIDGeoIDMapUtils.hpp"

#define BOOST_TEST_MODULE SourceIDGeoIDMapUtils_test // NOLINT

#include "boost/test/unit_test.hpp"

#include <set>
#include <vector>

using namespace dunedaq::daqdatafilelibs;
using dunedaq::daqdataformats::FragmentType;
using dunedaq::daqdataformats::RecordID;
using dunedaq::daqdataformats::SourceID;
using dunedaq::daqdataformats::SourceIDGeoIDMap;
using dunedaq::detdataformats::GeoID;
using Subdetector = dunedaq::detdataformats::DetID::Subdetector;

namespace {

const SourceID tpc_0{ SourceID::Subsystem::kDetectorReadout, 0 };
const SourceID tpc_1{ SourceID::Subsystem::kDetectorReadout, 1 };
const SourceID pds_0{ SourceID::Subsystem::kDetectorReadout, 10 };

const GeoID tpc_0_a{ Subdetector::kHD_TPC, 1, 0, 0 };
const GeoID tpc_0_b{ Subdetector::kHD_TPC, 1, 0, 1 };
const GeoID tpc_1_a{ Subdetector::kHD_TPC, 1, 1, 0 };
const GeoID pds_0_a{ Subdetector::kHD_PDS, 2, 0, 0 };

SourceIDGeoIDMap
make_map()
{
  SourceIDGeoIDMap the_map;
  the_map.add(tpc_0, tpc_0_a);
  the_map.add(tpc_0, tpc_0_b);
  the_map.add(tpc_1, tpc_1_a);
  the_map.add(pds_0, pds_0_a);
  return the_map;
}

} // namespace ""

BOOST_AUTO_TEST_SUITE(SourceIDGeoIDMapUtils_test)

BOOST_AUTO_TEST_CASE(GeoIDQueries)
{
  auto the_map = make_map();
  BOOST_REQUIRE_EQUAL(get_all_geo_ids(the_map).size(), 4);
  BOOST_REQUIRE_EQUAL(get_geo_ids(the_map, Subdetector::kHD_TPC).size(), 3);
  BOOST_REQUIRE_EQUAL(get_geo_ids(the_map, Subdetector::kHD_PDS).size(), 1);
  BOOST_REQUIRE(get_shared_geo_ids(the_map).empty());
  BOOST_REQUIRE((get_source_ids(the_map, tpc_0_a) == std::vector<SourceID>{ tpc_0 }));
}

BOOST_AUTO_TEST_CASE(EncodedRoundTrip)
{
  auto the_map = make_map();
  auto encoded = geo_id_map_to_encoded(the_map);
  BOOST_REQUIRE_EQUAL(encoded.size(), 3);
  BOOST_REQUIRE_EQUAL(encoded[tpc_0].size(), 2);
  BOOST_REQUIRE_EQUAL(encoded[tpc_0][0], tpc_0_a.encode());
  BOOST_REQUIRE(geo_id_map_from_encoded(encoded) == the_map);
}

// Reading a stored map is lenient: a GeoID stored under two SourceIDs is kept under both, reported
// by get_shared_geo_ids(), and has no single SourceID
BOOST_AUTO_TEST_CASE(StoredMapWithASharedGeoIDIsStillRead)
{
  auto encoded = geo_id_map_to_encoded(make_map());
  encoded[tpc_1].push_back(tpc_0_a.encode());
  auto the_map = geo_id_map_from_encoded(encoded);

  BOOST_REQUIRE((get_shared_geo_ids(the_map) == std::set<GeoID>{ tpc_0_a }));
  BOOST_REQUIRE((get_source_ids(the_map, tpc_0_a) == std::vector<SourceID>{ tpc_0, tpc_1 }));
  BOOST_REQUIRE(!the_map.get_source_id(tpc_0_a).has_value());
  BOOST_REQUIRE(the_map.get_source_id(tpc_0_b) == tpc_0);   // unaffected GeoIDs still have their SourceID
  BOOST_REQUIRE(geo_id_map_to_encoded(the_map) == encoded); // and nothing stored is lost
}

BOOST_AUTO_TEST_CASE(RestrictedToRecord)
{
  auto the_map = make_map();

  // a record in which the tpc_1 fragment is missing
  RecordIndex index(RecordID{ 5 }, SourceID(SourceID::Subsystem::kTRBuilder, 0));
  index.add_fragment(tpc_0, FragmentInfo{ FragmentType::kWIBEth, Subdetector::kHD_TPC });
  index.add_fragment(pds_0, FragmentInfo{ FragmentType::kDAPHNE, Subdetector::kHD_PDS });

  auto restricted = restricted_to(the_map, index);
  BOOST_REQUIRE_EQUAL(restricted.get_num_entries(), 3);
  BOOST_REQUIRE(restricted.get_geo_ids(tpc_1).empty());
  BOOST_REQUIRE_EQUAL(get_geo_ids(restricted, Subdetector::kHD_TPC).size(), 2);
  BOOST_REQUIRE(!restricted.get_source_id(tpc_1_a).has_value());
}

BOOST_AUTO_TEST_SUITE_END()
