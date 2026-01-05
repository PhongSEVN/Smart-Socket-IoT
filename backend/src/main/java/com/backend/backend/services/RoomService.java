package com.backend.backend.services;

import com.backend.backend.entities.Room;
import com.backend.backend.repositories.RoomRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.time.ZonedDateTime;
import java.util.List;
import java.util.Optional;

@Service
public class RoomService {

    @Autowired
    private RoomRepository roomRepository;

    public List<Room> findAll() {
        return roomRepository.findAllByDeletedAtIsNull();
    }

    public List<Room> findBySpaceId(Integer spaceId) {
        return roomRepository.findBySpace_IdAndDeletedAtIsNull(spaceId);
    }

    public List<Room> findByOwnerId(Integer ownerId) {
        return roomRepository.findByOwner_IdAndDeletedAtIsNull(ownerId);
    }

    public Optional<Room> findById(Integer id) {
        return roomRepository.findById(id).filter(room -> room.getDeletedAt() == null);
    }

    public Room save(Room room) {
        return roomRepository.save(room);
    }

    public void delete(Integer id) {
        Room room = findById(id).orElseThrow(() -> new RuntimeException("Room not found"));
        room.setDeletedAt(ZonedDateTime.now());
        roomRepository.save(room);
    }
}
