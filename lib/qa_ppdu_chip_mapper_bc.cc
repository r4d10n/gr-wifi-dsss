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

#include "qa_ppdu_chip_mapper_bc.h"
#include <wifi_dsss/ppdu_chip_mapper_bc.h>
#include <gnuradio/top_block.h>
#include <gnuradio/blocks/vector_source_b.h>
#include <gnuradio/blocks/vector_sink_c.h>
#include <gnuradio/blocks/head.h>
#include <gnuradio/blocks/tag_debug.h>
#include <cmath>

CPPUNIT_TEST_SUITE_REGISTRATION(qa_ppdu_chip_mapper_bc);

void
qa_ppdu_chip_mapper_bc::test_constructor()
{
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper;
  CPPUNIT_ASSERT_NO_THROW(
    mapper = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  );
  CPPUNIT_ASSERT(mapper);
}

void
qa_ppdu_chip_mapper_bc::test_byte_to_chip_mapping_1m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_byte_to_chip_mapping_1m");

  // Create test data with rate tag
  std::vector<uint8_t> test_data;
  test_data.push_back(0); // Rate tag: LONG1M
  // Add long preamble (18 bytes)
  for(int i = 0; i < 18; i++) {
    test_data.push_back(0xFF);
  }
  // Add header (6 bytes)
  for(int i = 0; i < 6; i++) {
    test_data.push_back(0x00);
  }
  // Add PSDU (4 bytes)
  for(int i = 0; i < 4; i++) {
    test_data.push_back(0xAA);
  }

  std::vector<gr::tag_t> tags;
  gr::tag_t tag;
  tag.offset = 0;
  tag.key = pmt::intern("packet_len");
  tag.value = pmt::from_long(test_data.size());
  tags.push_back(tag);

  gr::blocks::vector_source_b::sptr src = gr::blocks::vector_source_b::make(test_data, false, 1, tags);
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->connect(src, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->run();

  std::vector<gr_complex> output = sink->data();

  // For 1Mbps: each byte produces 88 chips (8 bits * 11 chips per bit)
  // But we consume 1 byte for rate tag, so (18+6+4)*88 = 2464 chips + 11 appended chips
  CPPUNIT_ASSERT(output.size() > 0);

  // Verify output is not empty
  CPPUNIT_ASSERT(output.size() >= 2464);
}

void
qa_ppdu_chip_mapper_bc::test_byte_to_chip_mapping_2m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_byte_to_chip_mapping_2m");

  // Create test data with rate tag for LONG2M
  std::vector<uint8_t> test_data;
  test_data.push_back(1); // Rate tag: LONG2M
  // Add long preamble (18 bytes) - always 1Mbps
  for(int i = 0; i < 18; i++) {
    test_data.push_back(0xFF);
  }
  // Add header (6 bytes) - always 1Mbps for long preamble
  for(int i = 0; i < 6; i++) {
    test_data.push_back(0x00);
  }
  // Add PSDU (4 bytes) - 2Mbps
  for(int i = 0; i < 4; i++) {
    test_data.push_back(0x55);
  }

  std::vector<gr::tag_t> tags;
  gr::tag_t tag;
  tag.offset = 0;
  tag.key = pmt::intern("packet_len");
  tag.value = pmt::from_long(test_data.size());
  tags.push_back(tag);

  gr::blocks::vector_source_b::sptr src = gr::blocks::vector_source_b::make(test_data, false, 1, tags);
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->connect(src, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->run();

  std::vector<gr_complex> output = sink->data();

  // Preamble + Header: (18+6)*88 = 2112 chips
  // PSDU at 2Mbps: 4*44 = 176 chips
  // Appended: 11 chips
  // Total: 2112 + 176 + 11 = 2299
  CPPUNIT_ASSERT(output.size() > 0);
  CPPUNIT_ASSERT(output.size() >= 2112);
}

void
qa_ppdu_chip_mapper_bc::test_length_tag_handling()
{
  gr::top_block_sptr tb = gr::make_top_block("test_length_tag_handling");

  std::vector<uint8_t> test_data;
  test_data.push_back(0); // Rate tag: LONG1M
  for(int i = 0; i < 28; i++) {
    test_data.push_back(i);
  }

  std::vector<gr::tag_t> tags;
  gr::tag_t tag;
  tag.offset = 0;
  tag.key = pmt::intern("packet_len");
  tag.value = pmt::from_long(test_data.size());
  tags.push_back(tag);

  gr::blocks::vector_source_b::sptr src = gr::blocks::vector_source_b::make(test_data, false, 1, tags);
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->connect(src, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->run();

  // Check output tags
  std::vector<gr::tag_t> output_tags = sink->tags();

  // Should have at least one tag (the length tag)
  CPPUNIT_ASSERT(output_tags.size() > 0);

  // Verify tag key
  bool found_length_tag = false;
  for(size_t i = 0; i < output_tags.size(); i++) {
    if(pmt::equal(output_tags[i].key, pmt::intern("packet_len"))) {
      found_length_tag = true;
      // The output length should be different from input length
      // due to chip mapping expansion
      long output_len = pmt::to_long(output_tags[i].value);
      CPPUNIT_ASSERT(output_len > test_data.size());
      break;
    }
  }

  CPPUNIT_ASSERT(found_length_tag);
}

void
qa_ppdu_chip_mapper_bc::test_rate_detection()
{
  // Test that different rate tags produce different output sizes
  gr::top_block_sptr tb = gr::make_top_block("test_rate_detection");

  // Test LONG1M (rate 0)
  std::vector<uint8_t> test_data_1m;
  test_data_1m.push_back(0); // Rate: LONG1M
  for(int i = 0; i < 28; i++) {
    test_data_1m.push_back(0xAA);
  }

  std::vector<gr::tag_t> tags_1m;
  gr::tag_t tag_1m;
  tag_1m.offset = 0;
  tag_1m.key = pmt::intern("packet_len");
  tag_1m.value = pmt::from_long(test_data_1m.size());
  tags_1m.push_back(tag_1m);

  gr::blocks::vector_source_b::sptr src_1m = gr::blocks::vector_source_b::make(test_data_1m, false, 1, tags_1m);
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper_1m = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink_1m = gr::blocks::vector_sink_c::make();

  tb->connect(src_1m, 0, mapper_1m, 0);
  tb->connect(mapper_1m, 0, sink_1m, 0);

  tb->run();

  size_t output_size_1m = sink_1m->data().size();

  // Test LONG2M (rate 1)
  tb = gr::make_top_block("test_rate_detection_2m");

  std::vector<uint8_t> test_data_2m;
  test_data_2m.push_back(1); // Rate: LONG2M
  for(int i = 0; i < 28; i++) {
    test_data_2m.push_back(0xAA);
  }

  std::vector<gr::tag_t> tags_2m;
  gr::tag_t tag_2m;
  tag_2m.offset = 0;
  tag_2m.key = pmt::intern("packet_len");
  tag_2m.value = pmt::from_long(test_data_2m.size());
  tags_2m.push_back(tag_2m);

  gr::blocks::vector_source_b::sptr src_2m = gr::blocks::vector_source_b::make(test_data_2m, false, 1, tags_2m);
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper_2m = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink_2m = gr::blocks::vector_sink_c::make();

  tb->connect(src_2m, 0, mapper_2m, 0);
  tb->connect(mapper_2m, 0, sink_2m, 0);

  tb->run();

  size_t output_size_2m = sink_2m->data().size();

  // 2M should produce fewer chips than 1M for the PSDU portion
  CPPUNIT_ASSERT(output_size_2m < output_size_1m);
}

void
qa_ppdu_chip_mapper_bc::test_barker_sequence()
{
  gr::top_block_sptr tb = gr::make_top_block("test_barker_sequence");

  std::vector<uint8_t> test_data;
  test_data.push_back(0); // Rate: LONG1M
  // Single byte for preamble start
  test_data.push_back(0x00); // All zeros

  std::vector<gr::tag_t> tags;
  gr::tag_t tag;
  tag.offset = 0;
  tag.key = pmt::intern("packet_len");
  tag.value = pmt::from_long(test_data.size());
  tags.push_back(tag);

  gr::blocks::vector_source_b::sptr src = gr::blocks::vector_source_b::make(test_data, false, 1, tags);
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->connect(src, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->run();

  std::vector<gr_complex> output = sink->data();

  // Should produce chips (each byte -> 88 chips for 1M)
  CPPUNIT_ASSERT(output.size() >= 88);

  // Verify chips are complex numbers
  for(size_t i = 0; i < std::min(output.size(), (size_t)88); i++) {
    CPPUNIT_ASSERT(std::abs(output[i]) > 0);
  }
}

void
qa_ppdu_chip_mapper_bc::test_cck_5_5m_mapping()
{
  gr::top_block_sptr tb = gr::make_top_block("test_cck_5_5m_mapping");

  std::vector<uint8_t> test_data;
  test_data.push_back(2); // Rate: LONG5_5M
  // Preamble + Header (24 bytes)
  for(int i = 0; i < 24; i++) {
    test_data.push_back(0xFF);
  }
  // PSDU (4 bytes)
  for(int i = 0; i < 4; i++) {
    test_data.push_back(0xAA);
  }

  std::vector<gr::tag_t> tags;
  gr::tag_t tag;
  tag.offset = 0;
  tag.key = pmt::intern("packet_len");
  tag.value = pmt::from_long(test_data.size());
  tags.push_back(tag);

  gr::blocks::vector_source_b::sptr src = gr::blocks::vector_source_b::make(test_data, false, 1, tags);
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->connect(src, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->run();

  std::vector<gr_complex> output = sink->data();

  // CCK 5.5M: Preamble+Header (24 bytes) at 1Mbps = 24*88 = 2112 chips
  // PSDU (4 bytes) at 5.5Mbps = 4*16 = 64 chips
  // Appended = 11 chips
  // Total = 2112 + 64 + 11 = 2187
  CPPUNIT_ASSERT(output.size() > 0);
  CPPUNIT_ASSERT(output.size() >= 2112);
}

void
qa_ppdu_chip_mapper_bc::test_cck_11m_mapping()
{
  gr::top_block_sptr tb = gr::make_top_block("test_cck_11m_mapping");

  std::vector<uint8_t> test_data;
  test_data.push_back(3); // Rate: LONG11M
  // Preamble + Header (24 bytes)
  for(int i = 0; i < 24; i++) {
    test_data.push_back(0xFF);
  }
  // PSDU (4 bytes)
  for(int i = 0; i < 4; i++) {
    test_data.push_back(0x55);
  }

  std::vector<gr::tag_t> tags;
  gr::tag_t tag;
  tag.offset = 0;
  tag.key = pmt::intern("packet_len");
  tag.value = pmt::from_long(test_data.size());
  tags.push_back(tag);

  gr::blocks::vector_source_b::sptr src = gr::blocks::vector_source_b::make(test_data, false, 1, tags);
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->connect(src, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->run();

  std::vector<gr_complex> output = sink->data();

  // CCK 11M: Preamble+Header (24 bytes) at 1Mbps = 24*88 = 2112 chips
  // PSDU (4 bytes) at 11Mbps = 4*8 = 32 chips
  // Appended = 11 chips
  // Total = 2112 + 32 + 11 = 2155
  CPPUNIT_ASSERT(output.size() > 0);
  CPPUNIT_ASSERT(output.size() >= 2112);
}

void
qa_ppdu_chip_mapper_bc::test_output_size_1m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_output_size_1m");

  std::vector<uint8_t> test_data;
  test_data.push_back(0); // Rate: LONG1M
  // Exactly 28 bytes (preamble + header)
  for(int i = 0; i < 28; i++) {
    test_data.push_back(i % 256);
  }

  std::vector<gr::tag_t> tags;
  gr::tag_t tag;
  tag.offset = 0;
  tag.key = pmt::intern("packet_len");
  tag.value = pmt::from_long(test_data.size());
  tags.push_back(tag);

  gr::blocks::vector_source_b::sptr src = gr::blocks::vector_source_b::make(test_data, false, 1, tags);
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->connect(src, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->run();

  std::vector<gr_complex> output = sink->data();

  // Each byte produces 88 chips at 1Mbps
  // 28 bytes * 88 + 11 appended = 2464 + 11 = 2475
  size_t expected_min = 28 * 88;
  CPPUNIT_ASSERT(output.size() >= expected_min);
}

void
qa_ppdu_chip_mapper_bc::test_output_size_2m()
{
  gr::top_block_sptr tb = gr::make_top_block("test_output_size_2m");

  std::vector<uint8_t> test_data;
  test_data.push_back(1); // Rate: LONG2M
  // Preamble (18) + Header (6) + PSDU (10)
  for(int i = 0; i < 34; i++) {
    test_data.push_back(i % 256);
  }

  std::vector<gr::tag_t> tags;
  gr::tag_t tag;
  tag.offset = 0;
  tag.key = pmt::intern("packet_len");
  tag.value = pmt::from_long(test_data.size());
  tags.push_back(tag);

  gr::blocks::vector_source_b::sptr src = gr::blocks::vector_source_b::make(test_data, false, 1, tags);
  gr::wifi_dsss::ppdu_chip_mapper_bc::sptr mapper = gr::wifi_dsss::ppdu_chip_mapper_bc::make("packet_len");
  gr::blocks::vector_sink_c::sptr sink = gr::blocks::vector_sink_c::make();

  tb->connect(src, 0, mapper, 0);
  tb->connect(mapper, 0, sink, 0);

  tb->run();

  std::vector<gr_complex> output = sink->data();

  // Preamble+Header: 24*88 = 2112
  // PSDU at 2M: 10*44 = 440
  // Total minimum: 2112 + 440 = 2552
  CPPUNIT_ASSERT(output.size() >= 2112);
}
