import React, { useState } from 'react';
import { MdArrowBack, MdAcUnit, MdAir, MdNightsStay, MdLoop } from 'react-icons/md';
import { BsToggle2Off, BsToggle2On, BsBatteryFull } from 'react-icons/bs';
import ScenesList from './ScenesList';

const ACView = ({ deviceId, onBack }) => {
    const [isOn, setIsOn] = useState(true);
    const [mode, setMode] = useState('cold'); 