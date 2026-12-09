/**
 * @file record_index.cpp Python bindings for RecordIndex, SourceIDSelector and the SourceIDGeoIDMap queries
 *
 * This is part of the DUNE DAQ Application Framework, copyright 2020.
 * Licensing/copyright details are in the COPYING file that you should have
 * received with this code.
 */

#include "registrators.hpp"

#include "daqdatafilelibs/RecordIndex.hpp"
#include "daqdatafilelibs/SourceIDGeoIDMapUtils.hpp"

#include "daqdataformats/TimeSlice.hpp"
#include "daqdataformats/TriggerRecord.hpp"

#include <pybind11/operators.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include <optional>

namespace py = pybind11;

namespace dunedaq::daqdatafilelibs::python {

void
register_record_index(py::module& m)
{
  using daqdataformats::FragmentType;
  using daqdataformats::SourceID;
  using detdataformats::DetID;

  py::class_<FragmentInfo>(m, "FragmentInfo")
    .def(py::init())
    .def(py::init([](FragmentType fragment_type, DetID::Subdetector subdetector) {
           return FragmentInfo{ fragment_type, subdetector };
         }),
         py::arg("fragment_type"),
         py::arg("subdetector"))
    .def_readwrite("fragment_type", &FragmentInfo::fragment_type)
    .def_readwrite("subdetector", &FragmentInfo::subdetector)
    .def(py::self == py::self);

  py::class_<SourceIDSelector>(m, "SourceIDSelector")
    .def(py::init([](std::optional<SourceID::Subsystem> subsystem,
                     std::optional<FragmentType> fragment_type,
                     std::optional<DetID::Subdetector> subdetector) {
           return SourceIDSelector{ subsystem, fragment_type, subdetector };
         }),
         py::arg("subsystem") = py::none(),
         py::arg("fragment_type") = py::none(),
         py::arg("subdetector") = py::none())
    .def_readwrite("subsystem", &SourceIDSelector::subsystem)
    .def_readwrite("fragment_type", &SourceIDSelector::fragment_type)
    .def_readwrite("subdetector", &SourceIDSelector::subdetector)
    .def("matches", &SourceIDSelector::matches, py::arg("source_id"), py::arg("info"));

  py::class_<RecordIndex>(m, "RecordIndex")
    .def(py::init())
    .def(py::init<const daqdataformats::RecordID&, const SourceID&>(),
         py::arg("record_id"),
         py::arg("header_source_id"))
    .def_static(
      "from_record", [](const daqdataformats::TriggerRecord& r) { return make_record_index(r); }, py::arg("record"))
    .def_static(
      "from_record", [](const daqdataformats::TimeSlice& r) { return make_record_index(r); }, py::arg("record"))
    .def("add_fragment", &RecordIndex::add_fragment, py::arg("source_id"), py::arg("info"))
    .def("get_record_id", &RecordIndex::get_record_id)
    .def("get_header_source_id", &RecordIndex::get_header_source_id)
    .def("get_fragments", &RecordIndex::get_fragments)
    .def("contains_fragment", &RecordIndex::contains_fragment, py::arg("source_id"))
    .def("get_fragment_info", &RecordIndex::get_fragment_info, py::arg("source_id"))
    .def("get_fragment_source_ids", &RecordIndex::get_fragment_source_ids, py::arg("selector") = SourceIDSelector{})
    .def(py::self == py::self);

  // The SourceIDGeoIDMap queries for file readers (SourceIDGeoIDMapUtils.hpp), as module functions
  m.def("geo_id_map_from_encoded", &geo_id_map_from_encoded, py::arg("encoded_map"));
  m.def("geo_id_map_to_encoded", &geo_id_map_to_encoded, py::arg("geo_id_map"));
  m.def("get_source_ids", &get_source_ids, py::arg("geo_id_map"), py::arg("geo_id"));
  m.def("get_shared_geo_ids", &get_shared_geo_ids, py::arg("geo_id_map"));
  m.def("get_all_geo_ids", &get_all_geo_ids, py::arg("geo_id_map"));
  m.def("get_geo_ids", &get_geo_ids, py::arg("geo_id_map"), py::arg("subdetector"));
  m.def("restricted_to", &restricted_to, py::arg("geo_id_map"), py::arg("record_index"));
}

} // namespace dunedaq::daqdatafilelibs::python
