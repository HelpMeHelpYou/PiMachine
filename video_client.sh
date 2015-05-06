#!/bin/bash
gst-launch-1.0  tcpclientsrc host=78.140.33.205 port=6789 ! videoparse  ! autovideosink

