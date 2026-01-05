package com.backend.backend.services;

import com.backend.backend.entities.User;
import com.backend.backend.entities.UserToken;
import com.backend.backend.repositories.UserRepository;
import com.backend.backend.repositories.UserTokenRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.time.ZonedDateTime;
import java.util.List;
import java.util.Optional;

@Service
public class UserService {

    @Autowired
    private UserRepository userRepository;

    @Autowired
    private UserTokenRepository userTokenRepository;

    public List<User> findAll() {
        return userRepository.findAllByDeletedAtIsNull();
    }

    public Optional<User> findById(Integer id) {
        