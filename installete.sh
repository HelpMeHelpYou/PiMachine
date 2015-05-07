#!/bin/bash

sudo apt-get -y install vim gstreamer-1.0 gstreamer-0.1 cmake telnet iperf
cd ~ 

git clone https://github.com/jimfenton/raspberry-gpio-daemon.git
