#!/bin/bash
LOG_FILE=log.txt

while true
do
date >> $LOG_FILE  && sudo ./get_value.sh | grep -i temp >> $LOG_FILE  && echo '' >> $LOG_FILE
sleep 300
done
