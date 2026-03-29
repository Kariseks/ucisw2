# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "")
  file(REMOVE_RECURSE
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/include/diskio.h"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/include/ff.h"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/include/ffconf.h"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/include/sleep.h"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/include/xilffs.h"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/include/xilffs_config.h"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/include/xilrsa.h"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/include/xiltimer.h"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/include/xtimer_config.h"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/lib/libxilffs.a"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/lib/libxilrsa.a"
  "/home/karol-pc/Documents/ucisw_2/i2c_00/zynq_fsbl/zynq_fsbl_bsp/lib/libxiltimer.a"
  )
endif()
