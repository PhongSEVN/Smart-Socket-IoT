package com.backend.backend.repositories;

import com.backend.backend.entities.SpaceMember;
import com.backend.backend.entities.SpaceMemberId;
import org.springframework.data.jpa.repository.JpaRepository;
import org.springframework.stereotype.Repository;

import java.util.List;

@Repository
public interface SpaceMemberRepository extends JpaRepository<SpaceMember, SpaceMemberId> {
    List<SpaceMember> findByUserId(Integer userId);

    List<SpaceMember> findBySpaceId(Integer spaceId);
}
