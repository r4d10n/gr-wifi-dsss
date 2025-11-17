/*
 * Copyright 2012 Free Software Foundation, Inc.
 *
 * This file is part of GNU Radio
 *
 * GNU Radio is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 *
 * GNU Radio is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with GNU Radio; see the file COPYING.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street,
 * Boston, MA 02110-1301, USA.
 */

/*
 * This class gathers together all the test cases for the gr-wifi_dsss
 * directory into a single test suite.  As you create new test cases,
 * add them here.
 */

#include "qa_wifi_dsss.h"
#include "qa_ppdu_prefixer.h"
#include "qa_ppdu_chip_mapper_bc.h"
#include "qa_chip_sync_c.h"
#include "qa_integration.h"

CppUnit::TestSuite *
qa_wifi_dsss::suite()
{
  CppUnit::TestSuite *s = new CppUnit::TestSuite("wifi_dsss");

  // Add unit test suites
  s->addTest(qa_ppdu_prefixer::suite());
  s->addTest(qa_ppdu_chip_mapper_bc::suite());
  s->addTest(qa_chip_sync_c::suite());

  // Add integration test suite
  s->addTest(qa_integration::suite());

  return s;
}
