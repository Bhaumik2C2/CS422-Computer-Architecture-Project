#!/usr/bin/env sh
set -eu

test_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
hw2_dir=$(CDPATH= cd -- "$test_dir/.." && pwd)
build_dir=$(mktemp -d "${TMPDIR:-/tmp}/cs422-hw2-tests.XXXXXX")
trap 'rm -rf "$build_dir"' EXIT HUP INT TERM

"${CXX:-g++}" \
	-std=c++17 \
	-Wall -Wextra -Wpedantic -Werror \
	-I"$test_dir" \
	-I"$hw2_dir/main/include" \
	"$test_dir/predictor_tests.cpp" \
	"$hw2_dir/main/src/predictor.cpp" \
	"$hw2_dir/main/src/btb.cpp" \
	"$hw2_dir/main/src/hashbtb.cpp" \
	-o "$build_dir/predictor_tests"

"$build_dir/predictor_tests"
