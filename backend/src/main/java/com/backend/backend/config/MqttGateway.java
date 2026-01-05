package com.backend.backend.config;

import org.springframework.integration.annotation.Gateway;
import org.springframework.integration.annotation.GatewayHeader;
import org.springframework.integration.annotation.MessagingGateway;
import org.springframework.integration.mqtt.support.MqttHeaders;

@MessagingGateway(defaultRequestChannel = "mqttOutboundChannel")
public interface MqttGateway {

    void sendToMqtt(String data);

    @Gateway(headers = @GatewayHeader(name = MqttHeaders.TOPIC, value = "home/relay"))
    void sendToRelay(String data);

    @Gateway(headers = @GatewayHeader(name = MqttHeaders.TOPIC, value = "home/timer"))
    void sendToTimer(String data);
}
