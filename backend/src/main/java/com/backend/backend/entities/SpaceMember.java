package com.backend.backend.entities;

import jakarta.persistence.*;
import lombok.Data;
import org.hibernate.annotations.CreationTimestamp;
import java.time.ZonedDateTime;

@Entity
@Table(name = "space_members")
@Data
public class SpaceMember {

    @EmbeddedId
    private SpaceMemberId id;

    @ManyToOne(fetch = FetchType.LAZY)
    @MapsId("spaceId")
    @JoinColumn(name = "space_id")
    private Space space;

    @ManyToOne(fetch = FetchType.LAZY)
    @MapsId("userId")
    @JoinColumn(name = "user_id")
    private User user;

    @Column(length = 50)
    private String role = "member";

    @CreationTimestamp
    @Column(name = "joined_at", updatable = false)
    private ZonedDateTime joinedAt;

    @Column(name = "deleted_at")
    private ZonedDateTime deletedAt;
}
