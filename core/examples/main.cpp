// SPDX-License-Identifier: MIT OR LicenseRef-CISST
// Copyright (c) 2016-2024 Johns Hopkins University

// Authors: Anton Deguet
// Created on: 2016-11-10

#include <cisstCommon/cmnUnits.h>
#include <cisstMultiTask/mtsCommandLineOptionsQt.h>
#include <cisstMultiTask/mtsTaskManager.h>
#include <sawHaplyService/mtsHaply.h>
#include <sawHaplyService/mtsHaplyQtWidget.h>

#include <QApplication>
#include <QMainWindow>


int main(int argc, char * argv[]) {
    // log configuration
    cmnLogger::SetMask(CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskFunction(CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskDefaultLog(CMN_LOG_ALLOW_ALL);
    cmnLogger::SetMaskClassMatching("mtsHaplySDK", CMN_LOG_ALLOW_ALL);
    cmnLogger::AddChannel(std::cerr, CMN_LOG_ALLOW_ERRORS_AND_WARNINGS);

    // parse options
    mtsCommandLineOptionsQt options;
    std::string jsonConfigFile = "";

    options.AddOptionOneValue("j",
                              "json-config",
                              "json configuration file",
                              cmnCommandLineOptions::OPTIONAL_OPTION,
                              &jsonConfigFile);

    // check that all required options have been provided
    if (!options.Parse(argc, argv, std::cerr)) {
        return -1;
    }

    // create the components
    mtsHaply * haply = new mtsHaply("HaplySDK");
    haply->Configure(jsonConfigFile);

    // add the components to the component manager
    mtsManagerLocal * componentManager = mtsComponentManager::GetInstance();
    componentManager->AddComponent(haply);

    // create a Qt user interface
    QApplication application(argc, argv);

    // organize all widgets in a tab widget
    QTabWidget * tabWidget = new QTabWidget;
    mtsHaplyQtWidget * deviceWidget;

    // Qt Widget(s)
    typedef std::list<std::string> NamesType;
    NamesType devices;
    haply->GetDeviceNames(devices);
    const NamesType::const_iterator endDevices = devices.end();
    NamesType::const_iterator device;
    for (device = devices.begin(); device != endDevices; ++device) {
        deviceWidget = new mtsHaplyQtWidget(*device + "-gui");
        deviceWidget->Configure();
        componentManager->AddComponent(deviceWidget);
        componentManager->Connect(deviceWidget->GetName(), "Device", haply->GetName(), *device);
        tabWidget->addTab(deviceWidget, (*device).c_str());
    }

    // custom user components
    options.Apply();

    // create and start all components
    componentManager->CreateAllAndWait(500.0 * cmn_s);
    componentManager->StartAllAndWait(500.0 * cmn_s);

    // run Qt user interface
    tabWidget->show();
    application.exec();

    // stop all logs
    cmnLogger::Kill();

    // kill all components and perform cleanup
    componentManager->KillAllAndWait(5.0 * cmn_s);
    componentManager->Cleanup();

    return 0;
}
