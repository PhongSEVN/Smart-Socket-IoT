import React, { useState } from 'react';
import { MdEdit, MdSearch, MdAdd, MdCheck, MdDelete, MdArrowBack, MdRemove } from 'react-icons/md';
import { motion } from 'framer-motion';

const Step4Devices = ({ houseName, address, rooms = [], devices = [], setDevices }) => {
    const [view, setView] = useState('list');
    