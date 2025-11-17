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

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include "qa_ppdu_prefixer.h"
#include <wifi_dsss/ppdu_prefixer.h>
#include <gnuradio/top_block.h>
#include <gnuradio/blocks/message_debug.h>
#include <gnuradio/blocks/vector_source_b.h>
#include <boost/thread.hpp>

CPPUNIT_TEST_SUITE_REGISTRATION(qa_ppdu_prefixer);

void
qa_ppdu_prefixer::test_constructor_long1m()
{
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer;
  CPPUNIT_ASSERT_NO_THROW(
    prefixer = gr::wifi_dsss::ppdu_prefixer::make(0); // LONG1M
  );
  CPPUNIT_ASSERT(prefixer);
}

void
qa_ppdu_prefixer::test_constructor_long2m()
{
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer;
  CPPUNIT_ASSERT_NO_THROW(
    prefixer = gr::wifi_dsss::ppdu_prefixer::make(1); // LONG2M
  );
  CPPUNIT_ASSERT(prefixer);
}

void
qa_ppdu_prefixer::test_constructor_long5_5m()
{
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer;
  CPPUNIT_ASSERT_NO_THROW(
    prefixer = gr::wifi_dsss::ppdu_prefixer::make(2); // LONG5_5M
  );
  CPPUNIT_ASSERT(prefixer);
}

void
qa_ppdu_prefixer::test_constructor_long11m()
{
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer;
  CPPUNIT_ASSERT_NO_THROW(
    prefixer = gr::wifi_dsss::ppdu_prefixer::make(3); // LONG11M
  );
  CPPUNIT_ASSERT(prefixer);
}

void
qa_ppdu_prefixer::test_constructor_short2m()
{
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer;
  CPPUNIT_ASSERT_NO_THROW(
    prefixer = gr::wifi_dsss::ppdu_prefixer::make(4); // SHORT2M
  );
  CPPUNIT_ASSERT(prefixer);
}

void
qa_ppdu_prefixer::test_constructor_short5_5m()
{
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer;
  CPPUNIT_ASSERT_NO_THROW(
    prefixer = gr::wifi_dsss::ppdu_prefixer::make(5); // SHORT5_5M
  );
  CPPUNIT_ASSERT(prefixer);
}

void
qa_ppdu_prefixer::test_constructor_short11m()
{
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer;
  CPPUNIT_ASSERT_NO_THROW(
    prefixer = gr::wifi_dsss::ppdu_prefixer::make(6); // SHORT11M
  );
  CPPUNIT_ASSERT(prefixer);
}

void
qa_ppdu_prefixer::test_update_rate()
{
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer;
  prefixer = gr::wifi_dsss::ppdu_prefixer::make(0);

  // Test updating to different rates
  CPPUNIT_ASSERT_NO_THROW(prefixer->update_rate(0)); // LONG1M
  CPPUNIT_ASSERT_NO_THROW(prefixer->update_rate(1)); // LONG2M
  CPPUNIT_ASSERT_NO_THROW(prefixer->update_rate(2)); // LONG5_5M
  CPPUNIT_ASSERT_NO_THROW(prefixer->update_rate(3)); // LONG11M
  CPPUNIT_ASSERT_NO_THROW(prefixer->update_rate(4)); // SHORT2M
  CPPUNIT_ASSERT_NO_THROW(prefixer->update_rate(5)); // SHORT5_5M
  CPPUNIT_ASSERT_NO_THROW(prefixer->update_rate(6)); // SHORT11M
}

void
qa_ppdu_prefixer::test_message_passing()
{
  gr::top_block_sptr tb = gr::make_top_block("test_message_passing");
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(0);
  gr::blocks::message_debug::sptr msg_debug = gr::blocks::message_debug::make();

  // Connect message ports
  tb->msg_connect(prefixer, "ppdu_out", msg_debug, "store");

  tb->start();

  // Create a test PSDU message
  std::vector<uint8_t> test_data;
  test_data.push_back(0x01);
  test_data.push_back(0x02);
  test_data.push_back(0x03);
  test_data.push_back(0x04);

  pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                             pmt::init_u8vector(test_data.size(), test_data));

  // Post message
  prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

  // Wait for processing
  boost::this_thread::sleep(boost::posix_time::milliseconds(100));

  tb->stop();
  tb->wait();

  // Check that a message was received
  CPPUNIT_ASSERT(msg_debug->num_messages() > 0);
}

void
qa_ppdu_prefixer::test_ppdu_generation_long1m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_ppdu_generation_long1m");
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(0);
  gr::blocks::message_debug::sptr msg_debug = gr::blocks::message_debug::make();

  tb->msg_connect(prefixer, "ppdu_out", msg_debug, "store");

  tb->start();

  // Create a test PSDU
  std::vector<uint8_t> test_data;
  for(int i = 0; i < 10; i++) {
    test_data.push_back(i);
  }

  pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                             pmt::init_u8vector(test_data.size(), test_data));

  prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

  boost::this_thread::sleep(boost::posix_time::milliseconds(100));

  tb->stop();
  tb->wait();

  // Verify message was received
  CPPUNIT_ASSERT(msg_debug->num_messages() > 0);

  // Get the message
  pmt::pmt_t received_msg = msg_debug->get_message(0);
  pmt::pmt_t blob = pmt::cdr(received_msg);

  size_t blob_len = pmt::blob_length(blob);
  const uint8_t* blob_data = static_cast<const uint8_t*>(pmt::blob_data(blob));

  // PPDU should contain: rate tag (1) + preamble (18) + header (6) + PSDU (10) bytes
  // Total expected: at least 35 bytes
  CPPUNIT_ASSERT(blob_len >= 35);

  // Check rate tag (first byte should be 0 for LONG1M)
  CPPUNIT_ASSERT_EQUAL((uint8_t)0, blob_data[0]);
}

void
qa_ppdu_prefixer::test_ppdu_generation_short2m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_ppdu_generation_short2m");
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(4);
  gr::blocks::message_debug::sptr msg_debug = gr::blocks::message_debug::make();

  tb->msg_connect(prefixer, "ppdu_out", msg_debug, "store");

  tb->start();

  // Create a test PSDU
  std::vector<uint8_t> test_data;
  for(int i = 0; i < 10; i++) {
    test_data.push_back(i);
  }

  pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                             pmt::init_u8vector(test_data.size(), test_data));

  prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

  boost::this_thread::sleep(boost::posix_time::milliseconds(100));

  tb->stop();
  tb->wait();

  CPPUNIT_ASSERT(msg_debug->num_messages() > 0);

  pmt::pmt_t received_msg = msg_debug->get_message(0);
  pmt::pmt_t blob = pmt::cdr(received_msg);

  size_t blob_len = pmt::blob_length(blob);
  const uint8_t* blob_data = static_cast<const uint8_t*>(pmt::blob_data(blob));

  // PPDU should contain: rate tag (1) + short preamble (9) + header (6) + PSDU (10) bytes
  // Total expected: at least 26 bytes
  CPPUNIT_ASSERT(blob_len >= 26);

  // Check rate tag (first byte should be 4 for SHORT2M)
  CPPUNIT_ASSERT_EQUAL((uint8_t)4, blob_data[0]);
}

void
qa_ppdu_prefixer::test_preamble_length()
{
  gr::top_block_sptr tb = gr::make_top_block("test_preamble_length");

  // Test long preamble
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer_long = gr::wifi_dsss::ppdu_prefixer::make(0);
  gr::blocks::message_debug::sptr msg_debug_long = gr::blocks::message_debug::make();

  tb->msg_connect(prefixer_long, "ppdu_out", msg_debug_long, "store");

  // Test short preamble
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer_short = gr::wifi_dsss::ppdu_prefixer::make(4);
  gr::blocks::message_debug::sptr msg_debug_short = gr::blocks::message_debug::make();

  tb->msg_connect(prefixer_short, "ppdu_out", msg_debug_short, "store");

  tb->start();

  // Create a test PSDU with fixed length
  std::vector<uint8_t> test_data;
  for(int i = 0; i < 10; i++) {
    test_data.push_back(0xAA);
  }

  pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                             pmt::init_u8vector(test_data.size(), test_data));

  // Send to both
  prefixer_long->to_basic_block()->_post(pmt::intern("psdu_in"), msg);
  prefixer_short->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

  boost::this_thread::sleep(boost::posix_time::milliseconds(100));

  tb->stop();
  tb->wait();

  // Get long preamble PPDU length
  pmt::pmt_t long_msg = msg_debug_long->get_message(0);
  size_t long_len = pmt::blob_length(pmt::cdr(long_msg));

  // Get short preamble PPDU length
  pmt::pmt_t short_msg = msg_debug_short->get_message(0);
  size_t short_len = pmt::blob_length(pmt::cdr(short_msg));

  // Long preamble should be 9 bytes longer than short preamble (18 - 9)
  CPPUNIT_ASSERT_EQUAL(long_len, short_len + 9);
}

void
qa_ppdu_prefixer::test_header_encoding()
{
  gr::top_block_sptr tb = gr::make_top_block("test_header_encoding");
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(0);
  gr::blocks::message_debug::sptr msg_debug = gr::blocks::message_debug::make();

  tb->msg_connect(prefixer, "ppdu_out", msg_debug, "store");

  tb->start();

  // Create a test PSDU
  std::vector<uint8_t> test_data;
  for(int i = 0; i < 20; i++) {
    test_data.push_back(i);
  }

  pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                             pmt::init_u8vector(test_data.size(), test_data));

  prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

  boost::this_thread::sleep(boost::posix_time::milliseconds(100));

  tb->stop();
  tb->wait();

  CPPUNIT_ASSERT(msg_debug->num_messages() > 0);

  pmt::pmt_t received_msg = msg_debug->get_message(0);
  pmt::pmt_t blob = pmt::cdr(received_msg);

  size_t blob_len = pmt::blob_length(blob);

  // Verify PPDU contains proper header
  // Rate tag (1) + Long preamble (18) + Header (6) + PSDU (20)
  CPPUNIT_ASSERT(blob_len >= 45);
}
