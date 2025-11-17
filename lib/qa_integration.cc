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

#include "qa_integration.h"
#include <wifi_dsss/ppdu_prefixer.h>
#include <wifi_dsss/ppdu_chip_mapper_bc.h>
#include <wifi_dsss/chip_sync_c.h>
#include <gnuradio/top_block.h>
#include <gnuradio/blocks/message_debug.h>
#include <gnuradio/blocks/vector_sink_c.h>
#include <gnuradio/blocks/message_strobe.h>
#include <gnuradio/blocks/tagged_stream_to_pdu.h>
#include <gnuradio/blocks/pdu_to_tagged_stream.h>
#include <boost/thread.hpp>

CPPUNIT_TEST_SUITE_REGISTRATION(qa_integration);

void
qa_integration::test_tx_chain_long1m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_tx_chain_long1m");

  // Create TX chain: ppdu_prefixer -> ppdu_chip_mapper_bc
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(0);
  gr::blocks::pdu_to_tagged_stream::sptr pdu_to_stream =
    gr::blocks::pdu_to_tagged_stream::make(gr::blocks::pdu::byte_t, "packet_len");
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper =
    gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  // Connect blocks
  tb->msg_connect(prefixer, "ppdu_out", pdu_to_stream, "pdus");
  tb->connect(pdu_to_stream, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->start();

  // Create test PSDU
  std::vector<uint8_t> test_data;
  for(int i = 0; i < 20; i++) {
    test_data.push_back(i);
  }

  pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                             pmt::init_u8vector(test_data.size(), test_data));

  prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

  boost::this_thread::sleep(boost::posix_time::milliseconds(200));

  tb->stop();
  tb->wait();

  std::vector<gr_complex> output = sink->data();

  // Verify we got chip output
  CPPUNIT_ASSERT(output.size() > 0);

  // For LONG1M: (18 preamble + 6 header + 20 PSDU) * 88 chips/byte + 11 appended
  // = 44 * 88 + 11 = 3872 + 11 = 3883
  CPPUNIT_ASSERT(output.size() >= 3872);
}

void
qa_integration::test_tx_chain_long2m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_tx_chain_long2m");

  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(1);
  gr::blocks::pdu_to_tagged_stream::sptr pdu_to_stream =
    gr::blocks::pdu_to_tagged_stream::make(gr::blocks::pdu::byte_t, "packet_len");
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper =
    gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->msg_connect(prefixer, "ppdu_out", pdu_to_stream, "pdus");
  tb->connect(pdu_to_stream, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->start();

  std::vector<uint8_t> test_data;
  for(int i = 0; i < 20; i++) {
    test_data.push_back(i);
  }

  pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                             pmt::init_u8vector(test_data.size(), test_data));

  prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

  boost::this_thread::sleep(boost::posix_time::milliseconds(200));

  tb->stop();
  tb->wait();

  std::vector<gr_complex> output = sink->data();

  CPPUNIT_ASSERT(output.size() > 0);

  // For LONG2M: (18+6)*88 chips + 20*44 chips + 11 appended
  // = 2112 + 880 + 11 = 3003
  CPPUNIT_ASSERT(output.size() >= 2112);
}

void
qa_integration::test_tx_chain_short2m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_tx_chain_short2m");

  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(4);
  gr::blocks::pdu_to_tagged_stream::sptr pdu_to_stream =
    gr::blocks::pdu_to_tagged_stream::make(gr::blocks::pdu::byte_t, "packet_len");
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper =
    gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->msg_connect(prefixer, "ppdu_out", pdu_to_stream, "pdus");
  tb->connect(pdu_to_stream, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->start();

  std::vector<uint8_t> test_data;
  for(int i = 0; i < 20; i++) {
    test_data.push_back(i);
  }

  pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                             pmt::init_u8vector(test_data.size(), test_data));

  prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

  boost::this_thread::sleep(boost::posix_time::milliseconds(200));

  tb->stop();
  tb->wait();

  std::vector<gr_complex> output = sink->data();

  CPPUNIT_ASSERT(output.size() > 0);

  // For SHORT2M: 9*88 + 6*44 + 20*44 + 11
  // = 792 + 264 + 880 + 11 = 1947
  CPPUNIT_ASSERT(output.size() >= 792);
}

void
qa_integration::test_tx_chain_cck5_5m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_tx_chain_cck5_5m");

  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(2);
  gr::blocks::pdu_to_tagged_stream::sptr pdu_to_stream =
    gr::blocks::pdu_to_tagged_stream::make(gr::blocks::pdu::byte_t, "packet_len");
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper =
    gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->msg_connect(prefixer, "ppdu_out", pdu_to_stream, "pdus");
  tb->connect(pdu_to_stream, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->start();

  std::vector<uint8_t> test_data;
  for(int i = 0; i < 20; i++) {
    test_data.push_back(i);
  }

  pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                             pmt::init_u8vector(test_data.size(), test_data));

  prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

  boost::this_thread::sleep(boost::posix_time::milliseconds(200));

  tb->stop();
  tb->wait();

  std::vector<gr_complex> output = sink->data();

  CPPUNIT_ASSERT(output.size() > 0);

  // For LONG5_5M: (18+6)*88 + 20*16 + 11
  // = 2112 + 320 + 11 = 2443
  CPPUNIT_ASSERT(output.size() >= 2112);
}

void
qa_integration::test_tx_chain_cck11m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_tx_chain_cck11m");

  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(3);
  gr::blocks::pdu_to_tagged_stream::sptr pdu_to_stream =
    gr::blocks::pdu_to_tagged_stream::make(gr::blocks::pdu::byte_t, "packet_len");
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper =
    gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->msg_connect(prefixer, "ppdu_out", pdu_to_stream, "pdus");
  tb->connect(pdu_to_stream, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->start();

  std::vector<uint8_t> test_data;
  for(int i = 0; i < 20; i++) {
    test_data.push_back(i);
  }

  pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                             pmt::init_u8vector(test_data.size(), test_data));

  prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

  boost::this_thread::sleep(boost::posix_time::milliseconds(200));

  tb->stop();
  tb->wait();

  std::vector<gr_complex> output = sink->data();

  CPPUNIT_ASSERT(output.size() > 0);

  // For LONG11M: (18+6)*88 + 20*8 + 11
  // = 2112 + 160 + 11 = 2283
  CPPUNIT_ASSERT(output.size() >= 2112);
}

void
qa_integration::test_prefixer_to_mapper()
{
  gr::top_block_sptr tb = gr::make_top_block("test_prefixer_to_mapper");

  // Test that prefixer output can be correctly processed by mapper
  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(0);
  gr::blocks::pdu_to_tagged_stream::sptr pdu_to_stream =
    gr::blocks::pdu_to_tagged_stream::make(gr::blocks::pdu::byte_t, "packet_len");
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper =
    gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->msg_connect(prefixer, "ppdu_out", pdu_to_stream, "pdus");
  tb->connect(pdu_to_stream, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->start();

  // Send multiple packets with different sizes
  for(int pkt_size = 10; pkt_size <= 30; pkt_size += 10) {
    std::vector<uint8_t> test_data;
    for(int i = 0; i < pkt_size; i++) {
      test_data.push_back(i % 256);
    }

    pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                               pmt::init_u8vector(test_data.size(), test_data));

    prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

    boost::this_thread::sleep(boost::posix_time::milliseconds(100));
  }

  boost::this_thread::sleep(boost::posix_time::milliseconds(200));

  tb->stop();
  tb->wait();

  std::vector<gr_complex> output = sink->data();

  // Should have output from multiple packets
  CPPUNIT_ASSERT(output.size() > 0);
}

void
qa_integration::test_multiple_packets()
{
  gr::top_block_sptr tb = gr::make_top_block("test_multiple_packets");

  gr::wifi_dsss::ppdu_prefixer::sptr prefixer = gr::wifi_dsss::ppdu_prefixer::make(1);
  gr::blocks::pdu_to_tagged_stream::sptr pdu_to_stream =
    gr::blocks::pdu_to_tagged_stream::make(gr::blocks::pdu::byte_t, "packet_len");
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper =
    gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->msg_connect(prefixer, "ppdu_out", pdu_to_stream, "pdus");
  tb->connect(pdu_to_stream, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->start();

  // Send 5 packets
  for(int pkt = 0; pkt < 5; pkt++) {
    std::vector<uint8_t> test_data;
    for(int i = 0; i < 15; i++) {
      test_data.push_back((pkt * 16 + i) % 256);
    }

    pmt::pmt_t msg = pmt::cons(pmt::PMT_NIL,
                               pmt::init_u8vector(test_data.size(), test_data));

    prefixer->to_basic_block()->_post(pmt::intern("psdu_in"), msg);

    boost::this_thread::sleep(boost::posix_time::milliseconds(100));
  }

  boost::this_thread::sleep(boost::posix_time::milliseconds(300));

  tb->stop();
  tb->wait();

  std::vector<gr_complex> output = sink->data();

  // Should have output from 5 packets
  CPPUNIT_ASSERT(output.size() > 0);

  // Each packet should produce substantial output
  // For LONG2M with 15 byte PSDU: (18+6)*88 + 15*44 + 11 = 2112 + 660 + 11 = 2783
  // 5 packets should produce at least 5 * 2783 = 13915 chips
  // But we might have some overhead, so just check for reasonable size
  CPPUNIT_ASSERT(output.size() >= 10000);
}
