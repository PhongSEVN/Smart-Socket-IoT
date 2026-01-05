import React, { useState, useEffect } from 'react';
import { MdArrowBack, MdSkipPrevious, MdSkipNext, MdPlayArrow, MdPause, MdKeyboardArrowDown } from 'react-icons/md';
import { BsToggle2Off, BsToggle2On, BsBatteryFull, BsSpotify } from 'react-icons/bs';
import ScenesList from './ScenesList';

const SpeakerView = ({ deviceId, onBack }) => {
    const [isOn, setIsOn] = useState(true);
    const [isPlaying, setIsPlaying] = useState(true);
    const [volume, setVolume] = useState(70);
    const [progress, setProgress] = useState(80); 