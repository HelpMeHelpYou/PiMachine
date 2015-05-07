#!/bin/bash
#gst-launch-1.0  tcpclientsrc host=78.140.33.205 port=6789 ! videoparse  ! autovideosink

gst-launch-1.0  tcpclientsrc host=78.140.33.205 port=6789 ! videoparse height=120 width=160 format=GST_VIDEO_FORMAT_YUY2  ! autovideosink
