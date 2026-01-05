package com.backend.backend.services;

import com.backend.backend.entities.Space;
import com.backend.backend.repositories.SpaceRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.time.ZonedDateTime;
import java.util.List;
import java.util.Optional;

@Service
public class SpaceService {

    @Autowired
    private SpaceRepository spaceRepository;

    public List<Space> findAll() {
        return spaceRepository.findAllByDeletedAtIsNull();
    }

    public List<Space> findByOwnerId(Integer ownerId) {
        return spaceRepository.findByOwnerIdAndDeletedAtIsNull(ownerId);
    }

    public Optional<Space> findById(Integer id) {
        return spaceRepository.findById(id).filter(space -> space.getDeletedAt() == null);
    }

    public Space save(Space space) {
        return spaceRepository.save(space);
    }

    public void delete(Integer id) {
        Space space = findById(id).orElseThrow(() -> new RuntimeException("Space not found"));
        space.setDeletedAt(ZonedDateTime.now());
        spaceRepository.save(space);
    }
}
