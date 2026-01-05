import React, { useState } from 'react';
import { MdEdit, MdMeetingRoom, MdDevices, MdPeople, MdMoreHoriz } from 'react-icons/md';
import noSpaceImg from '../../../../assets/img/no-space.png';
import AddRoomDrawer from './AddRoomDrawer';

const Step3Organize = ({ houseName, address, rooms = [], onAddRoom }) => {
    const [isDrawerOpen, setDrawerOpen] = useState(false);

    const handleSaveRoom = (newRoom) => {
        if (onAddRoom) {
            onAddRoom(newRoom);
        }
        setDrawerOpen(false);
    };

    return (
        <div style={{width: '100%', display: 'flex', flexDirection: 'column', alignItems: 'center'}}>
            { }
            <div style={styles.infoCard}>
                <img 
                src="https: