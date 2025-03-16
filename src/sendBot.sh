#!/bin/bash

BOT_TOKEN="8148370014:AAEBiss2xsNLIqt470LjHW9FCSJnHuAgVEI"
URL="https://api.telegram.org/bot$BOT_TOKEN/sendMessage"
ID="903400438"

if [[ $CI_JOB_STATUS = "success" ]]; then
    STATUS=✅
else
    STATUS=❌
fi

TEXT="Deploy stage: $1 $STATUS%0A%0AProject:+$CI_PROJECT_NAME%0AURL:+$CI_PROJECT_URL/pipelines/$CI_PIPELINE_ID/%0ABranch:+$CI_COMMIT_REF_SLUG"

curl -s -d "chat_id=$ID&disable_web_page_preview=1&text=$TEXT" $URL > /dev/null