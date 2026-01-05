package com.backend.backend.repositories;

import com.backend.backend.entities.SpaceSettings;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.stereotype.Repository;

import java.util.Optional;

@Repository
public interface SpaceSettingsRepository extends JpaRepository<SpaceSettings, Integer> {
    Optional<SpaceSettings> findBySpaceId(Integer spaceId);
}
