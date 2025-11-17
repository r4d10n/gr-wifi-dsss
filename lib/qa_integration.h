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

#ifndef _QA_INTEGRATION_H_
#define _QA_INTEGRATION_H_

#include <cppunit/extensions/HelperMacros.h>
#include <cppunit/TestCase.h>

class qa_integration : public CppUnit::TestCase
{
  CPPUNIT_TEST_SUITE(qa_integration);
  CPPUNIT_TEST(test_tx_chain_long1m);
  CPPUNIT_TEST(test_tx_chain_long2m);
  CPPUNIT_TEST(test_tx_chain_short2m);
  CPPUNIT_TEST(test_tx_chain_cck5_5m);
  CPPUNIT_TEST(test_tx_chain_cck11m);
  CPPUNIT_TEST(test_prefixer_to_mapper);
  CPPUNIT_TEST(test_multiple_packets);
  CPPUNIT_TEST_SUITE_END();

private:
  void test_tx_chain_long1m();
  void test_tx_chain_long2m();
  void test_tx_chain_short2m();
  void test_tx_chain_cck5_5m();
  void test_tx_chain_cck11m();
  void test_prefixer_to_mapper();
  void test_multiple_packets();
};

#endif /* _QA_INTEGRATION_H_ */
