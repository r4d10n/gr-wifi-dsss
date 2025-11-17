/* -*- c++ -*- */
/*
 * Copyright 2017 Teng-Hui Huang.
 *
 * This is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this software; see the file COPYING.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street,
 * Boston, MA 02110-1301, USA.
 */

#ifndef _QA_PPDU_PREFIXER_H_
#define _QA_PPDU_PREFIXER_H_

#include <cppunit/extensions/HelperMacros.h>
#include <cppunit/TestCase.h>

class qa_ppdu_prefixer : public CppUnit::TestCase
{
  CPPUNIT_TEST_SUITE(qa_ppdu_prefixer);
  CPPUNIT_TEST(test_constructor_long1m);
  CPPUNIT_TEST(test_constructor_long2m);
  CPPUNIT_TEST(test_constructor_long5_5m);
  CPPUNIT_TEST(test_constructor_long11m);
  CPPUNIT_TEST(test_constructor_short2m);
  CPPUNIT_TEST(test_constructor_short5_5m);
  CPPUNIT_TEST(test_constructor_short11m);
  CPPUNIT_TEST(test_update_rate);
  CPPUNIT_TEST(test_message_passing);
  CPPUNIT_TEST(test_ppdu_generation_long1m);
  CPPUNIT_TEST(test_ppdu_generation_short2m);
  CPPUNIT_TEST(test_preamble_length);
  CPPUNIT_TEST(test_header_encoding);
  CPPUNIT_TEST_SUITE_END();

private:
  void test_constructor_long1m();
  void test_constructor_long2m();
  void test_constructor_long5_5m();
  void test_constructor_long11m();
  void test_constructor_short2m();
  void test_constructor_short5_5m();
  void test_constructor_short11m();
  void test_update_rate();
  void test_message_passing();
  void test_ppdu_generation_long1m();
  void test_ppdu_generation_short2m();
  void test_preamble_length();
  void test_header_encoding();
};

#endif /* _QA_PPDU_PREFIXER_H_ */
