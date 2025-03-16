#!/bin/bash

BOT_TOKEN="7664279096:AAHCvUxv-lJHygu5CrDDOpaBz4__029rKI4"
URL="https://api.telegram.org/bot$BOT_TOKEN/sendMessage"
ID="903400438"

if [[ $CI_JOB_STATUS = "success" ]]; then
    STATUS=✅
else
    STATUS=❌
fi

DURATION=$(($CI_JOB_DURATION / 60)):$(($CI_JOB_DURATION % 60))

TEXT="Job: $CI_JOB_NAME $STATUS%0A%0A"
TEXT+="Commit:+$CI_COMMIT_MESSAGE%0A"
TEXT+="Author:+$CI_COMMIT_AUTHOR%0A"
TEXT+="Duration:+$DURATION+minutes%0A"
TEXT+="Runner:+$CI_RUNNER_DESCRIPTION%0A"
TEXT+="%0AProject:+$CI_PROJECT_NAME%0A"
TEXT+="URL:+$CI_PROJECT_URL/pipelines/$CI_PIPELINE_ID/%0A"
TEXT+="Branch:+$CI_COMMIT_REF_SLUG"

if [[ $CI_JOB_STATUS != "success" ]]; then
    LOGS=$(tail -n 10 $CI_PROJECT_DIR/$CI_JOB_NAME.log)
    TEXT+="%0A%0ALogs:%0A$LOGS"
fi

curl -s -d "chat_id=$ID&disable_web_page_preview=1&text=$TEXT" $URL > /dev/null