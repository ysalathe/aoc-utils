#!/bin/bash

# Note: execute this script in the top level repo
# folder of the current year or pass it an argument
# to the correct folder
if [ -z "$1" ]; then
  path=$(pwd)
else
  path=$1
fi

folder_name=$(basename $(realpath "$path"))

aoc_folder_prefix="aoc-"
aoc_folder_regex="s/$aoc_folder_prefix\([0-9]\+\)/\1/p"

year=$(echo $folder_name | sed -n $aoc_folder_regex)

if [ -z $year ]; then
  echo "Expecting the folder (first argument or working directory) to be named '${aoc_folder_prefix}YYYY', where YYYY is the year of the AoC challenge."
  exit 1
fi

# find the most recent day
day_file_prefix="day_"
day_file_regex="s/$day_file_prefix[0]*\([0-9]\+\)/\1/p"
echo $(ls -1 $path | sed -n $day_file_regex)
latest_day=$(ls -1 $path | sed -n $day_file_regex | sort -n | tail -1)

# create the folder for the new day
new_day=$(($latest_day + 1))
new_day_padded=$(printf "%02d" $new_day)
new_day_folder=$day_file_prefix$new_day_padded
new_day_path=$path/$new_day_folder
mkdir $new_day_path

# adapt the templates
language="cpp"
template_dir="$path/utils/templates/$language/day_dd"

replace_day="s/day_dd/day_${new_day_padded}/g"
replace_day_camelcase="s/\(d\|D\)ayDd/\1ay${new_day_padded}/g"
replace_year="s/[yY]\{4\}/${year}/g"

template_files=$(find $template_dir -type f)
for f in $template_files; do
  target_path=$new_day_path/$(realpath -s --relative-to=$template_dir $f | sed -e "$replace_year" -e "$replace_day")
  target_dir=$(dirname $target_path)
  echo $target_path
  mkdir -p $target_dir
  sed -e "$replace_year" -e "$replace_day" -e "$replace_day_camelcase" $f > "$target_path"
done

# hook it up to the parent's cmake
echo "add_subdirectory(${new_day_folder})" >> $path/CMakeLists.txt

