/**
 * @file registrators.hpp
 *
 * This is part of the DUNE DAQ Application Framework, copyright 2020.
 * Licensing/copyright details are in the COPYING file that you should have
 * received with this code.
 */

#ifndef DAQDATAFILELIBS_PYBINDSRC_REGISTRATORS_HPP_
#define DAQDATAFILELIBS_PYBINDSRC_REGISTRATORS_HPP_

#include <pybind11/pybind11.h>

namespace dunedaq::daqdatafilelibs::python {

void
register_file_metadata(pybind11::module& m);
void
register_raw_data_file(pybind11::module& m);
void
register_file_utils(pybind11::module& m);
void
register_recovery(pybind11::module& m);
void
register_record_index(pybind11::module& m);

} // namespace dunedaq::daqdatafilelibs::python

#endif // DAQDATAFILELIBS_PYBINDSRC_REGISTRATORS_HPP_
