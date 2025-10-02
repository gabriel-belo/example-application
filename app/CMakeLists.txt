#-------------------------------------------------------------------------------
# Zephyr Example Application
#
# Copyright (c) 2021 Nordic Semiconductor ASA
# SPDX-License-Identifier: Apache-2.0

#O CMakeLists.txt é o arquivo que gerencia o processo de compilação. Ele age como um roteiro para o CMake, 
#informando o que e como compilar.

cmake_minimum_required(VERSION 3.13.1)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

#Define o nome do seu projeto como "app" e informa que ele será compilado usando a linguagem C.
project(app LANGUAGES C)

#Esta linha diz ao CMake quais arquivos de código-fonte (.c) pertencem ao seu projeto.
target_sources(app PRIVATE src/main.c)
