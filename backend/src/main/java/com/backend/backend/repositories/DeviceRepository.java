package com.backend.backend.repositories;

import com.backend.backend.entities.Device;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.stereotype.Repository;

import java.util.List;

@Repository
public interface DeviceRepository extends JpaRepository<Device, Integer> {
    List<Device> findBySpace_Id(Integer spaceId);

    List<Device> findByRoom_Id(Integer roomId);

    List<Device> findAllByDeletedAtIsNull();

    List<Device> findBySpace_IdAndDeletedAtIsNull(Integer spaceId);

    List<Device> findByRoom_IdAndDeletedAtIsNull(Integer roomId);

    List<Device> findByOwner_IdAndDeletedAtIsNull(Integer ownerId);

    Device findBySerialNumber(String serialNumber);
}
