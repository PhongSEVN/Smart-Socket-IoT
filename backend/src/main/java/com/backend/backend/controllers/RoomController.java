package com.backend.backend.controllers;

import com.backend.backend.entities.Room;
import com.backend.backend.entities.User;
import com.backend.backend.services.RoomService;
import com.backend.backend.services.UserService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.util.List;

@RestController
@RequestMapping("/api/rooms")
public class RoomController {

    @Autowired
    private RoomService roomService;

    @Autowired
    private UserService userService;

    @GetMapping
    public List<Room> getAllRooms(
            @RequestParam(required = false) Integer spaceId,
            @RequestHeader("Authorization") String authHeader) {

        