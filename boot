#!/bin/sh
if [ ! -e /tmp/pocket.started ] && [ ! -e /mnt/disable-pocket ]; then
 touch /tmp/pocket.started
 /bin/sh /mnt/apps/pocketstart/start
fi
cd /mnt/gmenu2x
exec ./gmenu2x.original
