cmake_minimum_required(VERSION 3.20)
project(Producer-consumer)

add_executable(basic-simul basic-simul.c prod-consumer.c)
add_executable(extended-simul extended-simul.c prod-consumer.c)

