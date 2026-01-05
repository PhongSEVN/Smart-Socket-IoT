package com.backend.backend.repositories;

import com.backend.backend.entities.Space;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.stereotype.Repository;

import java.util.List;

@Repository
public interface SpaceRepository extends JpaRepository<Space, Integer> {
    List<Space> findByOwnerId(Integer ownerId);

    List<Space> findAllByDeletedAtIsNull();

    List<Space> findByOwnerIdAndDeletedAtIsNull(Integer ownerId);
}
