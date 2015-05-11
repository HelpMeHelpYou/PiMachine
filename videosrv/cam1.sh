#!/bin/bash

gst-launch-1.0 v4l2src device=/dev/video1 ! video/x-raw,format=YUY2,width=160,height=120, framerate=15/1 ! tcpserversink host=192.168.1.38 port=6790

