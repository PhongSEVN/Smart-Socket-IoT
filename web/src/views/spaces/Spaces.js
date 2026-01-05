import React, { useState, useEffect } from 'react';
import SetupWizard from './setup/SetupWizard';
import EmptySpaces from './EmptySpaces';
import ActiveSpaceDashboard from './ActiveSpaceDashboard';
import SocketView from '../device_views/SocketView';
import SpeakerView from '../device_views/SpeakerView';
import ACView from '../device_views/ACView';
import LampView from '../device_views/LampView';
import RouterView from '../device_views/RouterView';
import WebcamView from '../device_views/WebcamView';
import CCTVView from '../device_views/CCTVView';
import DiffuserView from '../device_views/DiffuserView';
import { apiService } from '../../services/api';

 
const Spaces = () => {
    