#!/bin/sh

umask 027

ulimit -t 20
ulimit -v 204800
ulimit -f 8192

exec timeout 30s ./main
