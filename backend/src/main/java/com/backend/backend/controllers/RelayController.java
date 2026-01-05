package com.backend.backend.controllers;

import com.backend.backend.config.MqttGateway;
import com.backend.backend.handler.DeviceWebSocketHandler;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.PathVariable;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

@RestController
@RequestMapping("/api/relay")
public class RelayController {

    @Autowired
    private MqttGateway mqttGateway;

    @Autowired
    private DeviceWebSocketHandler deviceWebSocketHandler;

    @Autowired
    private com.backend.backend.repositories.DeviceRepository deviceRepository;

    @PostMapping("/{status}")
    public String toggleRelay(@PathVariable String status) {
        