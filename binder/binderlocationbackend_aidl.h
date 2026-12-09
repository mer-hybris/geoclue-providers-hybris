/*
    Copyright (c) 2015 - 2020 Jolla Ltd.
    Copyright (c) 2018 Matti Lehtimäki <matti.lehtimaki@gmail.com>
    Copyright (c) 2025 Jolla Mobile Ltd

    This file is part of geoclue-hybris.

    Geoclue-hybris is free software; you can redistribute it and/or
    modify it under the terms of the GNU Lesser General Public
    License as published by the Free Software Foundation; either
    version 2.1 of the License.
*/

#ifndef BINDERLOCATIONBACKEND_AIDL_H
#define BINDERLOCATIONBACKEND_AIDL_H

#include "binderlocationbackend.h"

class BinderLocationBackendAidl : public BinderLocationBackend
{
    Q_OBJECT
public:
    BinderLocationBackendAidl(QObject *parent = 0);
    ~BinderLocationBackendAidl();

    static bool isSupported();

    bool initializationPending() const { return m_initializationPending; }
    void cancelInitialization();
    void handleGnssDeath();

    // Gnss
    bool gnssInit();
    bool gnssStart();
    bool gnssStop();
    void gnssCleanup();
    bool gnssInjectTime(HybrisGnssUtcTime timeMs,
                        int64_t timeReferenceMs,
                        int32_t uncertaintyMs);
    bool gnssInjectLocation(int timestamp,
                            double latitudeDegrees,
                            double longitudeDegrees,
                            float accuracyMeters);
    void gnssDeleteAidingData(HybrisGnssAidingData aidingDataFlags);
    bool gnssSetPositionMode(HybrisGnssPositionMode mode,
                             HybrisGnssPositionRecurrence recurrence,
                             uint32_t minIntervalMs,
                             uint32_t preferredAccuracyMeters,
                             uint32_t preferredTimeMs);

    // GnssDebug
    void gnssDebugInit();

    // GnnNi
    void gnssNiInit();
    void gnssNiRespond(int32_t notifId, HybrisGnssUserResponseType userResponse);

    // GnssXtra
    void gnssXtraInit();
    bool gnssXtraInjectXtraData(QByteArray &xtraData);

    // AGnss
    void aGnssInit();
    bool aGnssDataConnClosed();
    bool aGnssDataConnFailed();
    bool aGnssDataConnOpen(const QByteArray &apn, const QString &protocol);
    int aGnssSetServer(HybrisAGnssType type, const char* hostname, int port);

    // AGnssRil
    void aGnssRilInit();
    bool aGnssRilSetSetId(int type, const QByteArray &setId);
    bool aGnssRilSetRefLocation(const HybrisAGnssCell &cell);

protected:
    bool isReplySuccess(GBinderRemoteReply *reply);

private:
    enum InitialisationStage {
        InitialisationIdle,
        InitialisationCore,
        InitialisationExtensionFetch,
        InitialisationExtensionCallback
    };

    static void asyncReply(GBinderClient *client, GBinderRemoteReply *reply,
                           int status, void *user_data);
    void cancelPending();
    gulong transactAsync(GBinderClient *client, guint32 code,
                         GBinderLocalRequest *req);
    void processAsyncReply(GBinderRemoteReply *reply, int status);
    void finishInitialisation(bool success);

    bool m_initializationPending = false;
    GBinderClient *m_pendingClient = Q_NULLPTR;
    gulong m_pendingId = 0;
    InitialisationStage m_initialisationStage = InitialisationIdle;
    int m_extensionIndex = 0;
};

#endif // BINDERLOCATIONBACKEND_AIDL_H
