import React from 'react';
import { MdEdit, MdMeetingRoom, MdDevices, MdPeople, MdMoreHoriz, MdDelete } from 'react-icons/md';

const Step7Review = ({ houseName, address, rooms = [], devices = [], members = [] }) => {
    
    const connectedDevices = devices.filter(d => d.connected);

    return (
        <div style={{width: '100%', display: 'flex', flexDirection: 'column', alignItems: 'center'}}>
             
             { }
             <div style={styles.topCard}>
                <div style={{display: 'flex', gap: '20px', alignItems: 'center', flex: 1}}>
                    <img 
                        src="https: