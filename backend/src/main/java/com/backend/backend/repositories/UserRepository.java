package com.backend.backend.repositories;

import com.backend.backend.entities.User;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.stereotype.Repository;

import java.util.List;
import java.util.Optional;

@Repository
public interface UserRepository extends JpaRepository<User, Integer> {
    Optional<User> findByEmail(String email);

    List<User> findAllByDeletedAtIsNull();

    Optional<User> findByCurrentToken(String currentToken);
}
