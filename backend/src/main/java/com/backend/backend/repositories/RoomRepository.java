package com.backend.backend.repositories;

import com.backend.backend.entities.Room;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.stereotype.Repository;

import java.util.List;

@Repository
public interface RoomRepository extends JpaRepository<Room, Integer> {
    List<Room> findBySpace_Id(Integer spaceId);

    List<Room> findAllByDeletedAtIsNull();

    List<Room> findBySpace_IdAndDeletedAtIsNull(Integer spaceId);

    List<Room> findByOwner_IdAndDeletedAtIsNull(Integer ownerId);
}
