package com.backend.backend.entities;

import jakarta.persistence.Embeddable;
import lombok.Data;
import java.io.Serializable;

@Embeddable
@Data
public class SpaceMemberId implements Serializable {
    private Integer spaceId;
    private Integer userId;
}
