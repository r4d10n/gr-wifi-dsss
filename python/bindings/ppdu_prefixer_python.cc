/*
 * Copyright 2020 Free Software Foundation, Inc.
 *
 * This file is part of GNU Radio
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 */

#include <pybind11/complex.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

namespace py = pybind11;

#include <wifi_dsss/ppdu_prefixer.h>
// clang-format off
#include "docstrings/pydoc_macros.h"
#include "docstrings/ppdu_prefixer_pydoc_template.h"
// clang-format on

void bind_ppdu_prefixer(py::module& m)
{
    using ppdu_prefixer = ::gr::wifi_dsss::ppdu_prefixer;

    py::class_<ppdu_prefixer,
               gr::block,
               gr::basic_block,
               std::shared_ptr<ppdu_prefixer>>(
        m, "ppdu_prefixer", D(ppdu_prefixer))

        .def(py::init(&ppdu_prefixer::make),
             py::arg("rate"),
             D(ppdu_prefixer, make))

        .def("update_rate",
             &ppdu_prefixer::update_rate,
             py::arg("rate"),
             D(ppdu_prefixer, update_rate))

        ;
}
