#!/bin/bash

gst-launch-1.0 v4l2src device=/dev/video0 ! image/jpeg,width=1600,height=1200, framerate=15/1 ! tcpserversink host=0.0.0.0 port=6789





