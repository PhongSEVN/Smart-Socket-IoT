package com.backend.backend.entities;

import com.fasterxml.jackson.annotation.JsonIgnoreProperties;
import jakarta.persistence.*;
import lombok.Data;
import org.hibernate.annotations.CreationTimestamp;
import java.time.ZonedDateTime;

@Entity
@Table(name = "rooms")
@Data
@lombok.ToString(exclude = { "owner", "space" })
@JsonIgnoreProperties({ "hibernateLazyInitializer", "handler" })
public class Room {

    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private Integer id;

    @ManyToOne(fetch = FetchType.LAZY)
    @JoinColumn(name = "space_id")
    @com.fasterxml.jackson.annotation.JsonProperty(access = com.fasterxml.jackson.annotation.JsonProperty.Access.WRITE_ONLY)
    private Space space;

    @ManyToOne(fetch = FetchType.LAZY)
    @JoinColumn(name = "owner_id")
    @com.fasterxml.jackson.annotation.JsonProperty(access = com.fasterxml.jackson.annotation.JsonProperty.Access.WRITE_ONLY)
    private User owner;

    @com.fasterxml.jackson.annotation.JsonProperty("spaceId")
    public Integer getSpaceId() {
        return space != null ? space.getId() : null;
    }

    @com.fasterxml.jackson.annotation.JsonProperty("ownerId")
    public Integer getOwnerId() {
        return owner != null ? owner.getId() : null;
    }

    @Column(nullable = false, length = 100)
    private String name;

    @Column(length = 50)
    private String type;

    @CreationTimestamp
    @Column(name = "created_at", updatable = false)
    private ZonedDateTime createdAt;

    @Column(name = "deleted_at")
    private ZonedDateTime deletedAt;
}
