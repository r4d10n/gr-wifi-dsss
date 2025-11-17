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

#ifndef _QA_CHIP_SYNC_C_H_
#define _QA_CHIP_SYNC_C_H_

#include <cppunit/extensions/HelperMacros.h>
#include <cppunit/TestCase.h>

class qa_chip_sync_c : public CppUnit::TestCase
{
  CPPUNIT_TEST_SUITE(qa_chip_sync_c);
  CPPUNIT_TEST(test_constructor_long);
  CPPUNIT_TEST(test_constructor_short);
  CPPUNIT_TEST(test_constructor_invalid_threshold);
  CPPUNIT_TEST(test_set_preamble_type);
  CPPUNIT_TEST(test_threshold_parameter);
  CPPUNIT_TEST(test_barker_correlation);
  CPPUNIT_TEST(test_message_output);
  CPPUNIT_TEST_SUITE_END();

private:
  void test_constructor_long();
  void test_constructor_short();
  void test_constructor_invalid_threshold();
  void test_set_preamble_type();
  void test_threshold_parameter();
  void test_barker_correlation();
  void test_message_output();
};

#endif /* _QA_CHIP_SYNC_C_H_ */
