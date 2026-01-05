package com.backend.backend.services;

import com.backend.backend.entities.Device;
import com.backend.backend.repositories.DeviceRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;

import java.time.ZonedDateTime;
import java.util.List;
import java.util.Optional;

@Service
public class DeviceService {

    @Autowired
    private DeviceRepository deviceRepository;

    public List<Device> findAll() {
        return deviceRepository.findAllByDeletedAtIsNull();
    }

    public List<Device> findBySpaceId(Integer spaceId) {
        return deviceRepository.findBySpace_IdAndDeletedAtIsNull(spaceId);
    }

    public List<Device> findByRoomId(Integer roomId) {
        return deviceRepository.findByRoom_IdAndDeletedAtIsNull(roomId);
    }

    public List<Device> findByOwnerId(Integer ownerId) {
        return deviceRepository.findByOwner_IdAndDeletedAtIsNull(ownerId);
    }

    public Optional<Device> findById(Integer id) {
        return deviceRepository.findById(id).filter(device -> device.getDeletedAt() == null);
    }

    public Device save(Device device) {
        return deviceRepository.save(device);
    }

    public void delete(Integer id) {
        Device device = findById(id).orElseThrow(() -> new RuntimeException("Device not found"));
        device.setDeletedAt(ZonedDateTime.now());
        deviceRepository.save(device);
    }

    public Optional<Device> findBySerialNumber(String serialNumber) {
        return Optional.ofNullable(deviceRepository.findBySerialNumber(serialNumber));
    }
}
