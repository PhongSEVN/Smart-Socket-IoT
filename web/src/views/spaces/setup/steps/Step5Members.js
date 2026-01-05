import React, { useState } from 'react';
import { MdEdit, MdMeetingRoom, MdDevices, MdPeople, MdAdd, MdDelete, MdMailOutline, MdPersonOutline } from 'react-icons/md';

const Step5Members = ({ houseName, address, rooms = [], devices = [], members = [], onAddMember, onRemoveMember }) => {
    const [isInviting, setIsInviting] = useState(false);
    const [newMemberEmail, setNewMemberEmail] = useState('');
    const [newMemberName, setNewMemberName] = useState('');

    const handleInvite = () => {
        if (newMemberName && newMemberEmail) {
            onAddMember({
                name: newMemberName,
                email: newMemberEmail,
                role: 'Member',
                image: `https: