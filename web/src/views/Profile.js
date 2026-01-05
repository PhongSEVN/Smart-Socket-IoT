import React, { useState, useEffect } from 'react';
import { motion } from 'framer-motion';
import { MdAdd, MdMoreVert, MdPerson, MdEmail, MdPhone, MdLocationOn } from 'react-icons/md';

import { apiService } from '../services/api';

const Profile = () => {
    const [members, setMembers] = useState([]);

    useEffect(() => {
        const fetchMembers = async () => {
            try {
                const data = await apiService.members.getAll();
                if (data) setMembers(data);
            } catch (e) {
                console.error("Failed to fetch members", e);
                