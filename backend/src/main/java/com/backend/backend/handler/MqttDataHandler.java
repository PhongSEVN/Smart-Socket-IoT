package com.backend.backend.handler;

import com.backend.backend.entities.Device;
import com.backend.backend.entities.DeviceLog;
import com.backend.backend.repositories.DeviceLogRepository;
import com.backend.backend.repositories.DeviceRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Component;

import java.util.List;
import java.util.Map;

@Component
public class MqttDataHandler {

    @Autowired
    private DeviceWebSocketHandler wsHandler;

    @Autowired
    private DeviceRepository deviceRepo;

    @Autowired
    private DeviceLogRepository logRepo;

    public void handle(String payload) {
        