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

#include "qa_chip_sync_c.h"
#include <wifi_dsss/chip_sync_c.h>
#include <gnuradio/top_block.h>
#include <gnuradio/blocks/vector_source_c.h>
#include <gnuradio/blocks/message_debug.h>
#include <gnuradio/blocks/null_sink.h>
#include <gnuradio/math.h>
#include <boost/thread.hpp>
#include <cmath>

CPPUNIT_TEST_SUITE_REGISTRATION(qa_chip_sync_c);

void
qa_chip_sync_c::test_constructor_long()
{
  gr::wifi_dsss::chip_sync_c::sptr sync;
  CPPUNIT_ASSERT_NO_THROW(
    sync = gr::wifi_dsss::chip_sync_c::make(true, 0.7);
  );
  CPPUNIT_ASSERT(sync);
}

void
qa_chip_sync_c::test_constructor_short()
{
  gr::wifi_dsss::chip_sync_c::sptr sync;
  CPPUNIT_ASSERT_NO_THROW(
    sync = gr::wifi_dsss::chip_sync_c::make(false, 0.7);
  );
  CPPUNIT_ASSERT(sync);
}

void
qa_chip_sync_c::test_constructor_invalid_threshold()
{
  gr::wifi_dsss::chip_sync_c::sptr sync;

  // Negative threshold should throw
  CPPUNIT_ASSERT_THROW(
    sync = gr::wifi_dsss::chip_sync_c::make(true, -0.5),
    std::invalid_argument
  );
}

void
qa_chip_sync_c::test_set_preamble_type()
{
  gr::wifi_dsss::chip_sync_c::sptr sync;
  sync = gr::wifi_dsss::chip_sync_c::make(true, 0.7);

  // Test setting preamble type
  CPPUNIT_ASSERT_NO_THROW(sync->set_preamble_type(true));
  CPPUNIT_ASSERT_NO_THROW(sync->set_preamble_type(false));
  CPPUNIT_ASSERT_NO_THROW(sync->set_preamble_type(true));
}

void
qa_chip_sync_c::test_threshold_parameter()
{
  // Test with various threshold values
  gr::wifi_dsss::chip_sync_c::sptr sync1, sync2, sync3;

  CPPUNIT_ASSERT_NO_THROW(
    sync1 = gr::wifi_dsss::chip_sync_c::make(true, 0.5);
  );
  CPPUNIT_ASSERT(sync1);

  CPPUNIT_ASSERT_NO_THROW(
    sync2 = gr::wifi_dsss::chip_sync_c::make(true, 1.0);
  );
  CPPUNIT_ASSERT(sync2);

  // Threshold > 11 should be clamped
  CPPUNIT_ASSERT_NO_THROW(
    sync3 = gr::wifi_dsss::chip_sync_c::make(true, 15.0);
  );
  CPPUNIT_ASSERT(sync3);
}

void
qa_chip_sync_c::test_barker_correlation()
{
  gr::top_block_sptr tb = gr::make_top_block("test_barker_correlation");

  // Create a Barker sequence: {1,-1,1,1,-1,1,1,1,-1,-1,-1}
  std::vector<gr_complex> barker_seq;
  float barker[11] = {1,-1,1,1,-1,1,1,1,-1,-1,-1};

  // Add some leading zeros
  for(int i = 0; i < 50; i++) {
    barker_seq.push_back(gr_complex(0, 0));
  }

  // Add Barker sequence multiple times (for preamble)
  for(int rep = 0; rep < 20; rep++) {
    for(int i = 0; i < 11; i++) {
      barker_seq.push_back(gr_complex(barker[i], 0));
    }
  }

  // Add trailing zeros
  for(int i = 0; i < 50; i++) {
    barker_seq.push_back(gr_complex(0, 0));
  }

  gr::blocks::vector_source_c::sptr src = gr::blocks::vector_source_c::make(barker_seq);
  gr::wifi_dsss::chip_sync_c::sptr sync = gr::wifi_dsss::chip_sync_c::make(true, 0.7);
  gr::blocks::message_debug::sptr msg_debug = gr::blocks::message_debug::make();
  gr::blocks::null_sink::sptr sink = gr::blocks::null_sink::make(sizeof(gr_complex));

  tb->connect(src, 0, sync, 0);
  tb->msg_connect(sync, "psdu_out", msg_debug, "store");

  tb->run();

  // The block should be able to process the Barker sequence
  // (actual message output depends on having a valid frame structure)
}

void
qa_chip_sync_c::test_message_output()
{
  gr::top_block_sptr tb = gr::make_top_block("test_message_output");

  // Create a simple test signal
  std::vector<gr_complex> test_signal;

  // Add enough samples for processing
  for(int i = 0; i < 1000; i++) {
    test_signal.push_back(gr_complex(0.1, 0.1));
  }

  gr::blocks::vector_source_c::sptr src = gr::blocks::vector_source_c::make(test_signal);
  gr::wifi_dsss::chip_sync_c::sptr sync = gr::wifi_dsss::chip_sync_c::make(true, 0.7);
  gr::blocks::message_debug::sptr msg_debug = gr::blocks::message_debug::make();

  tb->msg_connect(sync, "psdu_out", msg_debug, "store");
  tb->connect(src, 0, sync, 0);

  tb->run();

  // The block should process without crashing
  // (actual PSDU detection requires valid signal structure)
}
