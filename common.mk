################################################################################
# \file common.mk
# \version 1.0
#
# \brief
# Settings shared across all projects.
#
################################################################################
# \copyright
# (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG.  SPDX-License-Identifier: Apache-2.0
# 
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
# 
#     http://www.apache.org/licenses/LICENSE-2.0
# 
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.
################################################################################

MTB_TYPE=PROJECT

# Target board/hardware (BSP).
# To change the target, it is recommended to use the Library manager
# ('make library-manager' from command line), which will also update Eclipse IDE launch
# configurations.
TARGET=KIT_PSE84_EVAL_EPC2

# Name of toolchain to use. Options include:
# ARM     - Arm Compiler (must be installed separately). 
TOOLCHAIN=ARM

ifeq ($(TOOLCHAIN),ARM)
#   Uncomment after importing the project and set path or set this variable as env variable in the PC.
#   CY_COMPILER_ARM_DIR=[path]
endif

# Toolchains supported by this code example. See README.md file.
# This is used by automated build systems to identify the supported toolchains.
MTB_SUPPORTED_TOOLCHAINS?=ARM

# Check if GCC_ARM used as toolchain. If yes, trigger an error
ifeq ($(TOOLCHAIN),GCC_ARM)
$(error This Code example supports only Arm compilers)
endif

# Default build configuration. Options include:
#
# Debug -- build with minimal optimizations, focus on debugging.
# Release -- build with full optimizations
# Custom -- build with custom configuration, set the optimization flag in CFLAGS
# 
# If CONFIG is manually edited, ensure to update or regenerate launch configurations 
# for your IDE.
CONFIG=Release

#########################################################################################
##################### Voice Core ########################################################

# Voice Core functionality. Options are
# LIMITED - Limited time functionality. (Default)
# FULL    - Full functionality.

CONFIG_VOICE_CORE_MODE=LIMITED

##########################################################################################
##################### Inferencing Library ################################################
# SENSORY - Sensory Inferencing engine on M55 and U55.
CONFIG_INFERENCING_LIB=SENSORY

#########################################################################################

############################# Use Case ###################################################

# Option to choose the inferencing library on High Performance core.
# SMART_LIGHTS - Smart Lights use-case
CONFIG_USECASE=SMART_LIGHTS

#########################################################################################
#########################################################################################


ifeq ($(CONFIG_INFERENCING_LIB),SENSORY)
MSP_STACK_SIZE=0x00004000

LDFLAGS+=--predefine="-DAPP_MSP_STACK_SIZE=$(MSP_STACK_SIZE)"
endif

# Search path for
# 1. Common source code shared between CM33 and CM55 cores.

SEARCH+=../common_modules


# Config file for postbuild sign and merge operations.
# NOTE: Check the JSON file for the command parameters
COMBINE_SIGN_JSON?=configs/boot_with_extended_boot.json

##########################################################################################
##########################################################################################

include ../common_app.mk
