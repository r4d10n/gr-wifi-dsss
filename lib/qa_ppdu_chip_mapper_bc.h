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

#ifndef _QA_PPDU_CHIP_MAPPER_BC_H_
#define _QA_PPDU_CHIP_MAPPER_BC_H_

#include <cppunit/extensions/HelperMacros.h>
#include <cppunit/TestCase.h>

class qa_ppdu_chip_mapper_bc : public CppUnit::TestCase
{
  CPPUNIT_TEST_SUITE(qa_ppdu_chip_mapper_bc);
  CPPUNIT_TEST(test_constructor);
  CPPUNIT_TEST(test_byte_to_chip_mapping_1m);
  CPPUNIT_TEST(test_byte_to_chip_mapping_2m);
  CPPUNIT_TEST(test_length_tag_handling);
  CPPUNIT_TEST(test_rate_detection);
  CPPUNIT_TEST(test_barker_sequence);
  CPPUNIT_TEST(test_cck_5_5m_mapping);
  CPPUNIT_TEST(test_cck_11m_mapping);
  CPPUNIT_TEST(test_output_size_1m);
  CPPUNIT_TEST(test_output_size_2m);
  CPPUNIT_TEST_SUITE_END();

private:
  void test_constructor();
  void test_byte_to_chip_mapping_1m();
  void test_byte_to_chip_mapping_2m();
  void test_length_tag_handling();
  void test_rate_detection();
  void test_barker_sequence();
  void test_cck_5_5m_mapping();
  void test_cck_11m_mapping();
  void test_output_size_1m();
  void test_output_size_2m();
};

#endif /* _QA_PPDU_CHIP_MAPPER_BC_H_ */
