#!/usr/bin/env bash

FILE_FIND_PATH="resources/kenney_scribbledungeons/PNG/Default_64px"

# for f in $(ls ${FILE_FIND_PATH}); do
#     if [ -f "${FILE_FIND_PATH}/${f}" ]; then
#         ENUM_STR=$(echo $f | tr a-z A-Z)
#         ENUM_STR=${ENUM_STR%.*}
#         ENUM_STR="TILEKIND_${ENUM_STR}"
#         echo "{ $ENUM_STR, \"${FILE_FIND_PATH}/$f\" },"
#     fi
# done

for f in $(ls ${FILE_FIND_PATH}); do
    if [ -f "${FILE_FIND_PATH}/${f}" ]; then
        ENUM_STR=$(echo $f | tr a-z A-Z)
        ENUM_STR=${ENUM_STR%.*}
        ENUM_STR="TILEKIND_${ENUM_STR}"
        echo "$ENUM_STR,"
    fi
done
