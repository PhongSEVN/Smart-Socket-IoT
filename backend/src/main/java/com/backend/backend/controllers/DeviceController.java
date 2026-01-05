package com.backend.backend.controllers;

import com.backend.backend.entities.Device;
import com.backend.backend.services.DeviceService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.util.List;
import java.util.Optional;

@RestController
@RequestMapping("/api/devices")
public class DeviceController {

    @Autowired
    private DeviceService deviceService;

    @Autowired
    private com.backend.backend.services.UserService userService;

    @Autowired
    private com.backend.backend.services.RoomService roomService;

    @GetMapping
    public List<Device> getAllDevices(
            @RequestParam(required = false) Integer spaceId,
            @RequestParam(required = false) Integer roomId,
            @RequestHeader(value = "Authorization", required = false) String authHeader) {

        Optional<com.backend.backend.entities.User> userOpt = Optional.empty();
        if (authHeader != null && authHeader.startsWith("Bearer ")) {
            String token = authHeader.substring(7);
            userOpt = userService.findByToken(token);
        }

        if (userOpt.isPresent()) {
            