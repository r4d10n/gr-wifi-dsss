/*
 * Copyright 2020 Free Software Foundation, Inc.
 *
 * This file is part of GNU Radio
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 */

#include <pybind11/pybind11.h>

#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <numpy/arrayobject.h>

namespace py = pybind11;

// Forward declarations of binding functions
void bind_ppdu_prefixer(py::module& m);
void bind_ppdu_chip_mapper_bc(py::module& m);
void bind_chip_sync_c(py::module& m);

// We need this hack because import_array() returns NULL
// for NumPy 1.7 onwards so we can't do it in a void function.
static void* init_numpy()
{
    import_array();
    return NULL;
}

// Module definition
PYBIND11_MODULE(wifi_dsss_python, m)
{
    // Initialize numpy arrays
    init_numpy();

    // Module docstring
    m.doc() = "Python bindings for gr-wifi-dsss module";

    // Bind each block
    bind_ppdu_prefixer(m);
    bind_ppdu_chip_mapper_bc(m);
    bind_chip_sync_c(m);
}
