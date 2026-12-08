// SPDX-License-Identifier: MIT OR LicenseRef-CISST
// Copyright (c) 2014-2023 Johns Hopkins University

// Authors: Anton Deguet
// Created on: 2014-07-21

#ifndef _mtsHaplyQtWidget_h
#define _mtsHaplyQtWidget_h

#include <cisstCommon/cmnUnits.h>
#include <cisstVector/vctForwardDeclarationsQt.h>

#include <cisstMultiTask/mtsForwardDeclarationsQt.h>
#include <cisstMultiTask/mtsComponent.h>
#include <cisstMultiTask/mtsIntervalStatistics.h>

#include <cisstParameterTypes/prmForwardDeclarationsQt.h>
#include <cisstParameterTypes/prmPositionCartesianGet.h>
#include <cisstParameterTypes/prmForceCartesianGet.h>

#include <QWidget>

// Always include last
#include <sawHaplyService/sawHaplyServiceQtExport.h>

class CISST_EXPORT mtsHaplyQtWidget: public QWidget, public mtsComponent
{
    Q_OBJECT;
    CMN_DECLARE_SERVICES(CMN_DYNAMIC_CREATION_ONEARG, CMN_LOG_ALLOW_DEFAULT);

 public:
    mtsHaplyQtWidget(const std::string & componentName, double periodInSeconds = 50.0 * cmn_ms);
    ~mtsHaplyQtWidget() {}

    void Configure(const std::string & filename = "");
    void Startup(void);
    void Cleanup(void);

 protected:
    virtual void closeEvent(QCloseEvent * event);

 private slots:
    void timerEvent(QTimerEvent * event);
    void SlotHold(void);
    void SlotFree(void);

 private:
    //! setup GUI
    void setupUi(void);
    int TimerPeriodInMilliseconds;

 protected:
    mtsInterfaceRequired * m_device_interface;

    struct {
        mtsFunctionRead measured_cp;
        mtsFunctionRead body_measured_cf;
        mtsFunctionVoid hold;
        mtsFunctionVoid free;
        mtsFunctionRead period_statistics;
        mtsFunctionRead get_button_names;
    } Device;

 private:
    prmPositionCartesianGet m_measured_cp;
    prmForceCartesianGet m_body_measured_cf;

    prmPositionCartesianGetQtWidget * QPCGWidget;
    vctForceTorqueQtWidget * QFTWidget;

    // timing
    mtsIntervalStatistics IntervalStatistics;
    mtsIntervalStatisticsQtWidget * QMIntervalStatistics;

    // messages
    mtsMessageQtWidget * QMMessage;

    // operating state
    prmOperatingStateQtWidget * QPOState;

    // buttons
    prmEventButtonQtWidgetComponent * QPBWidgetComponent;
};

CMN_DECLARE_SERVICES_INSTANTIATION(mtsHaplyQtWidget);

#endif // _mtsHaplyQtWidget_h
