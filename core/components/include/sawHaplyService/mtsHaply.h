// SPDX-License-Identifier: MIT OR LicenseRef-CISST
// Copyright (c) 2014-2023 Johns Hopkins University

// Authors: Anton Deguet
// Created on: 2014-07-17

#ifndef _mtsHaply_h
#define _mtsHaply_h

#include <cisstMultiTask/mtsTaskContinuous.h>
#include <memory>

#include <sawHaplyService/sawHaplyServiceExport.h> // always include last

class mtsHaplyDevice;
class mtsHaplySocket;

class CISST_EXPORT mtsHaply: public mtsTaskContinuous
{
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG, CMN_LOG_ALLOW_DEFAULT);

 public:
    mtsHaply(const std::string & componentName);
    mtsHaply(const mtsTaskContinuousConstructorArg & arg);
    ~mtsHaply(void);

    void Configure(const std::string & filename = "");
    void GetDeviceNames(std::list<std::string> & result) const;
    void GetButtonNames(const std::string & deviceName, std::list<std::string> & result) const;
    void Startup(void);
    void Run(void);
    void Cleanup(void);

    enum ControlModeType { UNDEFINED, SERVO_CP, SERVO_CF };

 protected:
    void Init(void);

    bool mConfigured;
    std::string m_uri = "ws://localhost:10001";

    struct {
        int Major;
        int Minor;
        int Release;
        int Revision;
    } mSDKVersion;

    int mNumberOfDevices;

    typedef std::list<mtsHaplyDevice *> DevicesType;
    DevicesType mDevices;

    std::unique_ptr<mtsHaplySocket> m_websocket;
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsHaply);

#endif // _mtsHaply_h
