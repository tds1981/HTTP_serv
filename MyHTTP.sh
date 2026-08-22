#!/bin/bash

cd /home/dima/HTTP_serv ;

LOG_FILE="script.log"
exec > >(tee -a "$LOG_FILE") 2>&1

PROCESS_NAME="./Myserv"
URL="http://innovation-tds.ru"

if wget --quiet "$URL"; then echo "$(date '+%Y-%m-%d %H:%M:%S') Сайт $URL работает"
                             rm *.html
else
if ! pidof "$PROCESS_NAME" > /dev/null; then 
    echo "$(date '+%Y-%m-%d %H:%M:%S') Процесс $PROCESS_NAME не запущен. Запускаю..."
    "$PROCESS_NAME" &
else
    echo "$(date '+%Y-%m-%d %H:%M:%S') Сайт не работает, но процесс $PROCESS_NAME уже запущен (PID: $(pidof "$PROCESS_NAME")). Перезапускаю процесс."
    kill $(pidof "$PROCESS_NAME")
    "$PROCESS_NAME" &
fi
fi
