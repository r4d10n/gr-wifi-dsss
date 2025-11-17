# Copyright 2011,2012 Free Software Foundation, Inc.
#
# This file is part of GNU Radio
#
# SPDX-License-Identifier: GPL-3.0-or-later
#

########################################################################
# Install example flowgraphs
########################################################################

install(FILES
    usrp_dsss_tx.grc
    usrp_dsss_rx.grc
    usrp_selfloop.grc
    sim_dsss_loopback.grc
    README.md
    CONVERSION_NOTES.md
    DESTINATION ${GR_PKG_DATA_DIR}/examples/wifi_dsss
)
