#bin/bash

start-stop-daemon -x $PWD/cam0.sh -b  --start
start-stop-daemon -x $PWD/cam1.sh -b --start
