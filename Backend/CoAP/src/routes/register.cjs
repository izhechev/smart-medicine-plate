const express = require('express');
const router = express.Router();
const registerController = require('../controllers/registerController.cjs');
const ROLES_LIST = require('../config/roles_list.cjs');
const verifyRoles = require('../middleware/verifyRoles.cjs')
const bodyParser = require('body-parser');


router.post('/', verifyRoles(ROLES_LIST.Admin), bodyParser.json(), registerController.handleNewUser);

module.exports = router;