#pragma once

#include"utils.h"

#define LOG_INFO(msg) std::cout<<"[INFO] "<< GetCurTime() << " " << msg <<std::endl;
#define LOG_WARN(msg) std::cout<<"[WARN] "<< GetCurTime() << " " << msg <<std::endl;
#define LOG_ERROR(msg) std::cout<<"[ERROR] "<< GetCurTime() << " " << msg <<std::endl;