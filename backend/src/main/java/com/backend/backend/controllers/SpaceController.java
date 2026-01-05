package com.backend.backend.controllers;

import com.backend.backend.entities.Space;
import com.backend.backend.services.SpaceService;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.http.ResponseEntity;
import org.springframework.web.bind.annotation.*;

import java.util.List;

@RestController
@RequestMapping("/api/spaces")
public class SpaceController {

    @Autowired
    private SpaceService spaceService;

    @GetMapping
    public List<Space> getAllSpaces(@RequestParam(required = false) Integer ownerId) {
        if (ownerId != null) {
            return spaceService.findByOwnerId(ownerId);
        }
        return spaceService.findAll();
    }

    @GetMapping("/{id}")
    public ResponseEntity<Space> getSpaceById(@PathVariable Integer id) {
        return spaceService.findById(id)
                .map(ResponseEntity::ok)
                .orElse(ResponseEntity.notFound().build());
    }

    @PostMapping
    public Space createSpace(@RequestBody Space space) {
        return spaceService.save(space);
    }

    @PutMapping("/{id}")
    public ResponseEntity<Space> updateSpace(@PathVariable Integer id, @RequestBody Space spaceDetails) {
        return spaceService.findById(id).map(existingSpace -> {
            existingSpace.setName(spaceDetails.getName());
            existingSpace.setAddress(spaceDetails.getAddress());
            