package com.backend.backend.entities;

import jakarta.persistence.*;
import lombok.Data;
import org.hibernate.annotations.UpdateTimestamp;
import java.time.ZonedDateTime;

@Entity
@Table(name = "space_settings")
@Data
public class SpaceSettings {

    @Id
    @Column(name = "space_id")
    private Integer spaceId;

    @OneToOne(fetch = FetchType.LAZY)
    @MapsId
    @JoinColumn(name = "space_id")
    private Space space;

    @Column(name = "temperature_unit", length = 5)
    private String temperatureUnit = "C";

    @Column(name = "notifications_enabled")
    private Boolean notificationsEnabled = true;

    @Column(name = "energy_saver_mode")
    private Boolean energySaverMode = false;

    @Column(name = "voice_control_enabled")
    private Boolean voiceControlEnabled = false;

    @UpdateTimestamp
    @Column(name = "updated_at")
    private ZonedDateTime updatedAt;

    @Column(name = "deleted_at")
    private ZonedDateTime deletedAt;
}
