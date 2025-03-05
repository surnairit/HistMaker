#!/bin/bash

# copy needs python file
cp Processing/Inputs/Samples_CItests/update_tags_csv.py .

# fetch current history CSV
git fetch origin
git checkout history-mw

# update the CSV
cat metrics.csv >> Processing/Inputs/Samples_CItests/mw_history.csv

# update the git tags
python update_tags_csv.py Processing/Inputs/Samples_CItests/mw_history.csv

# commit
git add Processing/Inputs/Samples_CItests/mw_history.csv
git commit -m "Update metrics"
if [ -z "${GIT_AUTHTOKEN}" ]; then
    echo "Use the login credentials to push the changes"
    url_host=`git remote get-url origin | sed -e "s/https:\/\/gitlab-ci-token:.*@//g"`
    git remote set-url origin https://"${CERN_USER}":"${SERVICE_PASS}"@${url_host}
else
    echo "Use the gitlab token to push the changes"
    url_host=`git remote get-url origin | sed -e "s/https:\/\/gitlab-ci-token:.*@//g"`
    git remote set-url origin "https://gitlab-ci-token:${GIT_AUTHTOKEN}@${url_host}"
fi

# push
git push origin history-mw
