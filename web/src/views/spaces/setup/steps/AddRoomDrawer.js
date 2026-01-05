import React, { useState } from 'react';
import ReactDOM from 'react-dom';
import { motion, AnimatePresence } from 'framer-motion';
import { MdClose, MdImage } from 'react-icons/md';

const AddRoomDrawer = ({ isOpen, onClose, onSave }) => {
    const [roomName, setRoomName] = useState('Living room');
    const [size, setSize] = useState(20);
    const [unit, setUnit] = useState('m2'); 